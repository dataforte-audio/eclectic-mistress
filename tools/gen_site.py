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

import hashlib
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SITE = ROOT / "site"
IMAGES = SITE / "images"
RENDER = ROOT / "build" / "render_modgui"
PRESETS_SRC = ROOT / "presets" / "eclecticmistress.json"
PRESETS_OUT = SITE / "presets.json"
STAMP = SITE / ".render-stamp"

# Everything the committed images are a function of. Hashing the inputs is
# platform-independent: comparing rendered pixels across cairo/freetype
# versions produces false failures, and comparing bytes is worse.
INPUTS = [
    Path("plugins/EclecticMistress/Artwork.hpp"),
    Path("tools/render_modgui.cpp"),
    Path("presets/eclecticmistress.json"),
    Path("tools/gen_site.py"),
]

HERO_SCALE = 1.5
PRESET_SCALE = 1.0


def slugify(name: str) -> str:
    slug = re.sub(r"[^a-z0-9]+", "-", name.lower()).strip("-")
    return re.sub(r"-{2,}", "-", slug)[:60].rstrip("-")


def render(out: Path, scale: float, values: list[float]) -> None:
    out.parent.mkdir(parents=True, exist_ok=True)
    cmd = [str(RENDER), "--preview", str(out), f"{scale:g}", *[f"{v:g}" for v in values]]
    subprocess.run(cmd, check=True, cwd=ROOT)


def input_digest() -> str:
    digest = hashlib.sha256()
    for rel in INPUTS:
        digest.update(rel.as_posix().encode())
        digest.update((ROOT / rel).read_bytes())
    digest.update(f"{HERO_SCALE:g}/{PRESET_SCALE:g}".encode())
    return digest.hexdigest()[:16]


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

    stamp = dest / ".render-stamp"
    stamp.write_text(f"{input_digest()}\n")
    written.append(stamp)
    return written


def check() -> int:
    """Fail when the committed fragment no longer matches its inputs."""
    problems = []

    committed = STAMP.read_text().strip() if STAMP.exists() else None
    if committed != input_digest():
        problems.append(f"site/.render-stamp is {committed or 'missing'}, inputs are now {input_digest()}")

    if not PRESETS_OUT.exists():
        problems.append(f"{PRESETS_OUT.relative_to(ROOT)} is missing")

    if problems:
        print("site/ is out of date — run `make site` and commit:")
        for problem in problems:
            print(f"  {problem}")
        return 1

    print(f"site/ is up to date ({input_digest()})")
    return 0


def main() -> int:
    if "--check" in sys.argv[1:]:
        return check()

    if not RENDER.exists():
        sys.exit(f"{RENDER} is missing — run `make build/render_modgui` first")

    IMAGES.mkdir(parents=True, exist_ok=True)
    build(SITE)
    print(f"wrote {PRESETS_OUT.relative_to(ROOT)} and {len(list(IMAGES.glob('*.png')))} images")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
