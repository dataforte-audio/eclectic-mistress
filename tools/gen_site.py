#!/usr/bin/env python3
"""Generate the website fragment's images and preset table.

The plugin's page lives in `site/`; this script keeps the parts that can rot
in sync with the parts that cannot:

  * `site/images/hero.png`          — the pedal at its default settings
  * `site/images/preset-<slug>.png` — the pedal at each preset's settings
  * `site/presets.json`             — names, values, sources and images

Everything is rendered by `build/render_modgui --preview`, the same artwork
the cairo UI and the modgui use, so a screenshot can never show a control the
plugin does not have. `--check` re-renders into a temporary directory and
fails if the committed files differ — run by `make site-check` in CI.

Usage:
    python3 tools/gen_site.py           # regenerate site/
    python3 tools/gen_site.py --check   # verify site/ is current
"""

import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SITE = ROOT / "site"
IMAGES = SITE / "images"
RENDER = ROOT / "build" / "render_modgui"
PRESETS_SRC = ROOT / "presets" / "eclecticmistress.json"
PRESETS_OUT = SITE / "presets.json"

HERO_SCALE = 1.5
PRESET_SCALE = 1.0


def slugify(name: str) -> str:
    slug = re.sub(r"[^a-z0-9]+", "-", name.lower()).strip("-")
    return re.sub(r"-{2,}", "-", slug)[:60].rstrip("-")


def render(out: Path, scale: float, values: list[float]) -> None:
    out.parent.mkdir(parents=True, exist_ok=True)
    cmd = [str(RENDER), "--preview", str(out), f"{scale:g}", *[f"{v:g}" for v in values]]
    subprocess.run(cmd, check=True, cwd=ROOT)


def build(dest: Path) -> list[Path]:
    """Write the fragment's generated files under `dest`; return their paths."""
    source = json.loads(PRESETS_SRC.read_text())
    parameters = source["parameters"]
    images = dest / "images"
    written: list[Path] = []

    hero = images / "hero.png"
    render(hero, HERO_SCALE, [float(source["defaults"][p]) for p in parameters])
    written.append(hero)

    table = []
    used: dict[str, int] = {}
    for preset in source["presets"]:
        slug = slugify(preset["name"])
        used[slug] = used.get(slug, 0) + 1
        if used[slug] > 1:
            slug = f"{slug}-{used[slug]}"

        values = {p: float(preset["values"][p]) for p in parameters}
        image = images / f"preset-{slug}.png"
        render(image, PRESET_SCALE, [values[p] for p in parameters])
        written.append(image)

        entry = {
            "name": preset["name"],
            "values": values,
            "image": f"images/{image.name}",
        }
        if preset.get("artist"):
            entry["artist"] = preset["artist"]
        songs = preset.get("songs") or []
        if songs:
            entry["song"] = songs[0] if len(songs) == 1 else ", ".join(songs[:2])
        if preset.get("source"):
            entry["source"] = preset["source"]
        table.append(entry)

    presets_json = dest / "presets.json"
    presets_json.write_text(json.dumps(table, indent=2) + "\n")
    written.append(presets_json)
    return written


def images_match(a: Path, b: Path, tolerance: float = 0.4) -> bool:
    """Compare two renders.

    Byte equality is too strict: cairo and freetype rasterise slightly
    differently across distributions, so a correct render can have different
    bytes. Compare decoded pixels with a small mean-difference tolerance
    instead — moving a knob changes far more than antialiasing does.
    """
    if a.read_bytes() == b.read_bytes():
        return True
    try:
        from PIL import Image, ImageChops, ImageStat
    except ImportError:
        return False
    with Image.open(a) as ia, Image.open(b) as ib:
        if ia.size != ib.size:
            return False
        diff = ImageChops.difference(ia.convert("RGB"), ib.convert("RGB"))
        mean = sum(ImageStat.Stat(diff).mean) / 3.0
        return mean <= tolerance


def main() -> int:
    if not RENDER.exists():
        sys.exit(f"{RENDER} is missing — run `make build/render_modgui` first")

    check = "--check" in sys.argv[1:]

    if not check:
        IMAGES.mkdir(parents=True, exist_ok=True)
        build(SITE)
        print(f"wrote {PRESETS_OUT.relative_to(ROOT)} and {len(list(IMAGES.glob('*.png')))} images")
        return 0

    with tempfile.TemporaryDirectory() as tmp:
        tmp_path = Path(tmp)
        build(tmp_path)
        stale = []
        for generated in sorted(tmp_path.rglob("*")):
            if not generated.is_file():
                continue
            committed = SITE / generated.relative_to(tmp_path)
            if not committed.exists():
                stale.append(f"{committed.relative_to(ROOT)} (missing)")
            elif generated.suffix == ".png":
                if not images_match(committed, generated):
                    stale.append(f"{committed.relative_to(ROOT)} (differs)")
            elif committed.read_bytes() != generated.read_bytes():
                stale.append(f"{committed.relative_to(ROOT)} (differs)")
        if stale:
            print("site/ is out of date — run `make site` and commit:")
            for path in stale:
                print(f"  {path}")
            return 1
    print("site/ is up to date")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
