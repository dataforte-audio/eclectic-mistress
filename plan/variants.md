# Electric Mistress variant study

Planning note (not shipped documentation). Scope: which circuit variants exist,
what actually differs, and how they can be folded into this plugin without
turning it into a different product.

**Status: Phases 1 and 2 implemented** (five-position MODEL, per-model
tables, feedback saturator, VOLUME, modern flanger/chorus mode, stereo
`out_r` with MONO/SPLIT/WIDE, big-box artwork, presets, tests, README).
See the implementation checklist at the end.

Sources are listed at the end. Values marked **measured** come from a
measurement; values marked **estimate** are judgements to be fitted during
implementation. Do not present estimates as measurements in the README.

## 1. The families

The "Electric Mistress" name covers four analog circuit families plus two
digital/hybrid pedals:

| Family | Years | Supply | BBD | Audio path | LFO/VCO |
|---|---|---|---|---|---|
| Standard V1–V5 | 1976–80 | 18 V (12 V reg.) | SAD1024A | unity buffer, inverting gain stage, passive mix, response network | V2-style |
| Deluxe V1–V3 ("big box") | 1978–81 | mains, 15 V reg. | SAD1024A | 741 inverting input stage + 4558 stage, active mixer with de-emphasis | Deluxe LFO/VCO |
| Standard V6 | 1981 | 9 V | SAD1024A | V2-style audio path | Deluxe LFO/VCO |
| Deluxe reissue V4/V5 + XO | 1999– | mains / 9 V boosted | RD5106A | revised 4558 path, RD5106, passive/active mix | LM324/LM311, 15 µF timing cap |
| Stereo Electric Mistress | 2007 | 9 V | none (digital) | digital flanger **and** chorus, shared rate | digital |
| Neo Mistress | 2009+ | 9 V | hybrid | digital delay line, analog dry/mix | digital |

Within the standard V1–V5 the audio path is essentially unchanged (V4/V5
differ in a few resistor values, the regulator transistor and the PCB); the
V1 lacked the Filter Matrix switch, added very early. So a single "1976 18 V"
model covers V1–V5.

The Deluxe V1 and V2 schematics are nearly identical. The V4/V5 reissues
(RD5106A) are a different audio path and LFO from the SAD1024 Deluxe, so they
deserve their own model rather than a "Deluxe" sub-option.

## 2. Measurements that matter

Delay (BBD):

| Family | Flange sweep | Filter Matrix | LFO min | LFO max |
|---|---|---|---|---|
| Standard V2 | 1.2–10.7 ms (measured, VCO) | 1.2–10.7 ms (same VCO) | 0.067 Hz (measured) | 8 Hz (current estimate; ~10 Hz reported) |
| Deluxe V2 | 0.8–6 ms (measured on one unit) | 1–10 ms (same unit) | 0.042–0.05 Hz (measured) | 10–12 Hz (measured/analysis) |
| Standard V6 | 0.8–7.2 ms (measured, VCO) | 0.8–7.2 ms (VCO; matrix may reach further) | 0.047 Hz (measured) | ~10 Hz (estimate) |
| Reissue V4/V5 | 1.0–7.0 ms (estimate from VCO + LFO range) | 1–11.2 ms (measured, VCO) | 0.026 Hz (measured) | ~10 Hz (estimate) |

Notes:

- The Deluxe's **flange sweep is narrower than its Filter Matrix range**: the
  LFO only reaches ~5 V while Range in Matrix can reach ~8.5 V. The Fractal
  measurement of a Deluxe V2 (0.8–6 ms normal, 1–10 ms matrix) is the clearest
  evidence. The current plugin uses one range for both modes; a Deluxe model
  should split them.
- Metzger's Deluxe V2 VCO graph gives 0.5–7.7 ms in Matrix; the bench
  simulator gives 1–7.4 ms. Unit/trim variation is real; pick the Fractal
  numbers for normal/matrix and document the spread.
- The reissue's LFO taper is unresolved: the schematic shows a 10 kΩ linear
  Rate pot with a 15 µF integrator, but the measured 0.026 Hz minimum implies a
  much larger effective resistance (~640 kΩ). Use the measured endpoints with
  the same exponential law as the other models and say the taper is an
  estimate.
- The V2 top speed of 8 Hz is an existing judgement call; others measure
  ~10 Hz on V2s. Do not change it silently: it moves the existing presets.

Feedback (COLOR):

- Standard V2: maximum ~0.5 (measured comb peaks, Axe-Fx match). Current model.
- Deluxe: the bench simulator sets the feedback trim at 0.84 and measures
  ~13 dB comb peaks; the EHX manual says COLOR at maximum can self-oscillate
  and that this is normal. So the Deluxe sits near unity, unit-dependent.
- V6/reissue: same COLOR/trim topology; assume 0.5–0.8, with the reissue
  manual again warning about oscillation at maximum.
- A model whose feedback can approach unity needs a **saturator inside the
  feedback loop**. The current tanh sits after the mix and cannot bound a loop
  gain ≥ 1 (it would grow without limit / go non-finite). This is the single
  most important DSP change for the Deluxe model.

Tone (Metzger's average responses, approximate dB relative to 400 mV in):

| Frequency | V2 | Deluxe V2 | V6 | Reissue |
|---|---|---|---|---|
| 100 Hz | −14 | −9 | −10 | −12 |
| 500 Hz | −10 | −3 | −12 | −6 |
| 1 kHz | −8 | −2 | −11 | −4 |
| 3 kHz | −4 | −2 | −12 | −6 |
| 10 kHz | −4 | −5 | −14 | −14 |
| 20 kHz | −6 | −12 | −18 | −30 |

These are averages over delay times, so they include the comb; use them as
targets for a per-model input HP / output LP / gain fit, not as a transfer
function. The qualitative story is solid:

- V2: bass-cut, bright, famous volume drop.
- Deluxe: much fuller lows, slightly louder mids, darker extreme top; fixed
  the volume drop of the standard unit (in the SAD1024 era).
- V6: darker and quieter than V2.
- Reissue: darkest and slowest; still has a volume drop in practice.

Circuit details worth knowing:

- Deluxe input: 27 nF / 390 kΩ (≈15 Hz) into a 741 at −1; then 33 nF / 100 kΩ
  (≈48 Hz) into a 4558 stage with a treble pre-emphasis (~1.7× at 3 kHz,
  240 k / 300–500 p). The output mixer is a 4558 inverting summer: dry and wet
  each 160 k, feedback 100 k ∥ (68 k + 1 n) ∥ 180 p, so each path ≈0.63 and the
  de-emphasis undoes the pre-emphasis. Net: the pre/de-emphasis pair is a BBD
  noise-reduction trick and is transparent for both dry and wet, so the model
  can skip it (or include it for authenticity; it does not change the tone).
- Deluxe feedback: COLOR 10 k linear into the 741's + input, with a 100 k trim
  and 68 k + 33 n (≈70 Hz highpass). More full-range than the V2's feedback.
- V6 feedback: 82 k + 3.3 n (≈586 Hz highpass), so the regeneration is
  thinner/brighter than V2's. Worth a per-model feedback highpass in a second
  fidelity pass.
- Deluxe outputs: a Flanged Out and a Direct (Dry) Out; the Direct Out is the
  raw input and is 180° out of phase with the flanged output. This is a real
  stereo use of the pedal and is reproduced for free if the plugin gets a
  second output.
- The XO is the same reissue circuit in a smaller 9 V (internally boosted)
  box, with the same Flanged/Dry outputs.

## 3. Clones and mods

The clones are derivatives, not new circuit families. Their value is in the
extra controls and the BBD substitutions:

| Clone | Based on | Extra controls / notes | Maps to |
|---|---|---|---|
| PastFX Elastic Mattress | V2 18 V, MN3007 | Blend, Level, Bright, Bass cut; latest version adds stereo out | V2 + MIX/VOLUME (optional BRIGHT/BASS) |
| PastFX Deluxe Elastic Mattress | Deluxe, MN3007 | Blend, Level, ± feedback, 70s/80s voicing, Filter Matrix | Deluxe + MIX/VOLUME (optional VOICING/±FB) |
| Retro-Sonic Flanger | V2 18 V, reworked LFO/VCO | none (just a cleaner V2) | V2 |
| Madbean Current Lover | "9 V Deluxe" DIY schematic, MN3007/MN3207 | FDBK, VOL, bias/clock/limit trimmers | Deluxe/V6 hybrid; not a separate EHX model |
| "The Gilmour" | Deluxe V4, RD5106A | none | Reissue |
| Mooer E-Lady | digital mini | none | not a circuit model |
| EHX Neo Mistress | hybrid: digital delay, analog dry/mix | Rate/Range/Color + matrix | not a circuit model |

Conclusions: the clone market validates adding **BLEND (already MIX)** and
**LEVEL (VOLUME)**; BRIGHT/BASS/±feedback/voicing are optional extras, not
required for a faithful model set. The BBD substitution (MN3007 vs SAD1024 vs
RD5106A) changes delay range and headroom, which the per-model delay/gain
tables already capture approximately.

## 4. The Stereo Electric Mistress is not a circuit variant

The 2007 Stereo Electric Mistress is digital: a flanger and a chorus with
separate depth controls, a shared Rate, Filter Matrix folded into the low end
of the Rate knob (CCW–10 o'clock), and two outputs. There is no public
schematic; its algorithm is not the SAD1024/RD5106 circuit. It cannot be added
as a "model" of the analog DSP.

**Decision: include the four analog models plus a clearly labelled "modern"
mode inspired by the Stereo EM; add stereo outputs in a second phase.**

The modern mode is an original design, not a circuit model:

- It is the fifth position of MODEL, labelled "modern" (not "Stereo").
- A second, shorter delay tap (a chorus voice) runs off the same LFO; it has
  no feedback and a sweep around 1–5 ms.
- Rate is shared. RATE below ~3/10 is the Filter Matrix equivalent: the LFO is
  disconnected and RATE sets the static delays by hand, as on the Stereo EM.
- Control mapping without adding a sixth knob:
  - COLOR = flanger depth (0–10) in this mode, with the flanger feedback fixed
    at its factory maximum;
  - MIX = chorus depth (0–10);
  - RANGE = flanger sweep width (an extension; the original has none);
  - VOLUME = output trim.
  The artwork prints "FLANGE" and "CHORUS" under COLOR and MIX when the modern
  mode is selected, so the semantic switch is visible. The analog modes keep
  COLOR = feedback and MIX = dry/wet.
- It is documented as an original modern extension, not an emulation of the
  digital pedal.

Stereo outputs (phase 2): keep the existing `out` and add `out_r`.

- MONO: both outputs carry the mono mix (default, backward compatible).
- SPLIT: `out` = flanged mix, `out_r` = inverted raw input — exactly the
  Deluxe's Flanged/Direct pair (and the XO's Dry Out).
- WIDE: `out` = dry + wet, `out_r` = dry − wet; mono sum = dry. In the modern
  mode the chorus voice can lean to one side and the flange to the other.
This is source-based for the Deluxe and a standard technique otherwise; it
does not pretend to clone the digital pedal.

## 5. Proposed model table for the plugin

Five positions behind one `MODEL` enumeration, current V2 as index 0:

| Index | Label (user-facing, no trademarks) | Delay flange | Delay matrix | LFO | Gmax | Tone fit | Gain |
|---|---|---|---|---|---|---|---|
| 0 | 1976 18 V | 1.2–10.7 ms | 1.2–10.7 ms | 0.067–8 Hz | 0.50 | current 300 Hz HP / 6 kHz LP | 0.50 |
| 1 | 1979 mains | 0.8–6 ms | 1–10 ms | 0.05–10 Hz | 0.84 (self-osc option) | ~100–150 Hz HP / ~10 kHz LP | 0.63 |
| 2 | 1981 9 V | 0.8–7.2 ms | 0.8–7.2 ms | 0.047–10 Hz | 0.50 | ~31 Hz HP / ~5 kHz LP | 0.30–0.35 |
| 3 | 1999 reissue | 1.0–7.0 ms | 1.0–11.2 ms | 0.026–10 Hz | 0.50–0.84 | ~16 Hz HP / ~4 kHz LP, steeper | 0.45 |
| 4 | modern | 0.8–6 ms (flange) + 1–5 ms chorus tap | RATE sets the static delay | 0.05–10 Hz; RATE < 3 = static | 0.84 fixed | flatter, ~8 kHz LP | 0.63 |

Tone corners and gains are **estimates** fitted to the average responses;
delay/LFO/feedback values are anchored to measurements. Keep the labels
descriptive ("1979 mains", "1981 9 V"), not "Deluxe" or "Electric Mistress":
those are EHX product names and stay in the README/code comments only.

The optional sixth "9 V big-box" (Deluxe audio path + 9 V) for the Madbean
Current Lover is **not** in the chosen set; the Deluxe and 1981 models bracket
it closely enough. It can be added later without changing the enum order if
appended as index 5.

## 6. DSP changes

Keep the existing structure (resonant comb, triangle LFO, dry+wet sum) and
parameterise it:

```
model  = nentry("model[name:MODEL]", 0, 0, 4, 1);
volume = hslider("volume[name:VOLUME]", 0, -18, 12, 0.1); // dB
stereo = nentry("stereo[name:STEREO]", 0, 0, 2, 1);       // phase 2
```

Per-model `sel5(model, …)` tables for:

- `D_LO/D_HI` for flange and for Filter Matrix (split them for the Deluxe);
- `F_MIN/F_MAX` (same exponential rate law; document the reissue taper);
- `G_MAX`, plus a feedback saturator `FB_LIM * tanh(u/FB_LIM)` **inside** the
  loop so near-unity models stay bounded;
- input HP, output LP (and optional feedback HP), output gain, output limiter
  threshold.

The modern mode adds a second, shorter delay line (chorus tap, no feedback,
1–5 ms, same LFO, optionally offset in phase) and two depth laws: COLOR =
flange depth, MIX = chorus depth. Its `MATRIX` behaviour is folded into RATE
(RATE < 3 stops the LFO and sets the static delays), as on the Stereo EM. The
mode is an original extension; keep it behind the model selector and document
it as such.

The current comb already evaluates `v[n] + v[n-d]`, which is correct: the
"dry" is the gain-stage output (input + feedback), not the raw input. Keep
that structure; for the stereo matrix return `v[n]` and `v[n-d]` separately.

Volume: the models have different levels (V2 drop, Deluxe fuller, V6 quieter);
a dB trim after the mix. Default 0 dB.

Self-oscillation: with `G_MAX = 0.84` the Deluxe is very resonant but stable
(bench trim). If the manual's self-oscillation at COLOR max is wanted, set
`G_MAX ≈ 1.0` and rely on the loop saturator; document that the hardware's
internal trim sets the real maximum (units vary, factory procedure sets it
just below oscillation).

## 7. Controls, UI, compatibility

Parameters (append, do not insert):

```
rate, range, color, mix, matrix, model, volume[, stereo], bypass
```

Appending keeps the existing LV2 control symbols/indices (`rate`…`matrix`) and
only moves `lv2_enabled`. Existing pedalboards keep working. Program 0 must
stay the V2 defaults with model=0, volume=0.

UI (chosen): redraw a wider **big-box** face, in the 1979 Deluxe proportions,
with the four knobs RATE / RANGE / COLOR / VOLUME in a row, the MIX mini knob
in the black field, a 5-position MODEL rotary whose printed strip shows the
current model name, and the FLANGE / FILTER MATRIX slide. The artwork prints
"FLANGE" and "CHORUS" under COLOR and MIX when the modern mode is selected.
The desktop UI and the modgui are re-rendered from the same `Artwork.hpp`;
the screenshot, the UI-test coordinates and the modgui check all move with it.

If stereo is added (phase 2): `out` stays the first output; add `out_r` and a
3-position MONO/SPLIT/WIDE selector (a second small rotary or a top-edge
switch). The modgui already iterates audio outputs, so it only needs the
second jack's CSS. The top Makefile sed must also rewrite `lv2_out_r` →
`out_r`.

`tests/em_test.c` and the UI test hard-code the port layout
(`P_ENABLED 7`, `portmap:lv2_enabled=7`); every added parameter shifts them.

## 8. Presets

- Keep the four V2 presets, adding `model: 0` and `volume: 0`.
- Add documented Deluxe settings: the EHX manual's rotating-speaker recipe
  (rate near max, range near min, color about half) on model 1; a "COLOR max"
  setting demonstrating the resonance/self-oscillation the manual describes
  (label it as a house/demonstration setting).
- Metzger's version-comparison soundfile settings are documented as a
  comparison, not artist settings. If included, label them "Metzger
  comparison" and state the clock→pot conversion assumption; do not call them
  Gilmour settings.
- No artist settings are published for the V6 or the reissue; ship none rather
  than invent them.
- Modern mode: house settings for "stereo chorus", "flange + chorus", and a
  static Filter Matrix equivalent; label them as house/original settings.
- Stereo (phase 2): house settings for SPLIT (two-amp Deluxe) and WIDE; label
  as house.

## 9. Tests and docs

Per-model checks:

- Filter-Matrix notch positions match each model's delay range.
- Feedback peak lift matches `G_MAX` (V2 +6 dB, Deluxe ~+13 dB at 0.84).
- Rate: measure the LFO period at min/max (envelope/zero-crossing) and compare
  with the table.
- Deluxe at COLOR max: finite and bounded (self-oscillation if enabled).
- Model switch while running: no click, no non-finite state (or reset the
  delay lines on model change; document).
- Stereo: MONO has out == out_r; WIDE's mono sum is the dry; SPLIT's out_r is
  the inverted input.
- Sample rates 44.1–192 kHz, random controls, bypass, silence.

Docs: per-model signal path, sources, the estimate/deviation list (tone fits,
reissue rate taper, V6/reissue feedback maxima, output gains), and the
trademark/label note. Note that the V2's 300 Hz input HP is an existing
approximation; a circuit-faithful V2 would use ~15 Hz input + a wet-path
highpass, which changes the established sound and all existing presets, so it
is deliberately left alone unless asked.

## 10. Phases (agreed)

1. **Models + modern mode + big-box face** (main work): five-position enum,
   per-model tables, feedback saturator, volume, chorus tap, presets, tests,
   redrawn artwork/modgui, README. ~3–4 days.
2. **Stereo**: `out_r`, MONO/SPLIT/WIDE, modgui jacks, tests. ~1 day.
3. No clone-style extras beyond VOLUME (MIX already covers Blend). Optional
   later: BRIGHT/BASS/±FEEDBACK/voicing if requested.

## 11. Decisions (this round)

1. Models: four analog + a "modern" flanger/chorus mode (five positions).
2. Stereo: phase 2, backward compatible (`out` retained, `out_r` added).
3. Face: redraw as the wider big-box layout.
4. Extra controls: VOLUME only (plus the mode-specific FLANGE/CHORUS labels
   that reuse COLOR and MIX).
5. Labels: descriptive ("1976 18 V", "1979 mains", "1981 9 V", "1999 reissue",
   "modern"); no "Deluxe" or "Electric Mistress" on the panel.

## 12. Implementation checklist (Phase 1)

1. **Done** — `src/eclecticmistress.dsp`: model/volume controls, `sel5` tables,
   feedback saturator, chorus tap, modern static mode; `make dsp`.
2. **Done** — `src/eclecticmistress.h` + `em_glue.h`: port enum order
   rate, range, color, mix, matrix, model, volume, (stereo), bypass.
3. **Done** — `plugins/EclecticMistress/DistrhoPluginInfo.h` + plugin class:
   parameters, model enumeration names, program table sizing.
4. **Done** — `presets/eclecticmistress.json` + `make presets`: model/volume in
   every entry, new documented/house presets.
5. **Done** — `Artwork.hpp` + `UIEclecticMistress.cpp` + `tools/render_modgui.cpp`:
   big-box face, model rotary, volume knob; `make screenshot`, `make modgui`.
6. **Done** — `tests/em_test.c`, `tests/ui_test.c`, `tests/modgui_check.py`,
   top Makefile coordinates/ports: per-model checks and the shifted
   `lv2_enabled` index.
7. **Done** — `README.md`: per-model signal path, controls, presets, sources,
   estimates.

**Phase 2 (done):** `out_r` added while keeping `out`; MONO/SPLIT/WIDE
selector on the face and in the host parameters; SPLIT = flanged/inverted
direct, WIDE = dry±wet (modern: chorus inverted on the right); modgui
stereo strip and the two output jacks; raw-LV2 and CLAP stereo tests.

## Sources

- Ralf Metzger, *The Electric Mistress Mystery Page*: version index, history,
  how-it-works, VCO/LFO/frequency-response measurements, schematics for the
  standard V2–V6 and Deluxe V1–V5.
  <http://www.metzgerralf.de/elekt/stomp/mistress/>
- Fractal Audio forum, "MOAEE – Electric Mistress Flanger" (Deluxe V2 delay
  ranges: 0.8–6 ms normal, 1–10 ms matrix; rate 0.07–10 Hz; flanged/direct
  outputs out of phase).
  <https://forum.fractalaudio.com/threads/moaee-electric-mistress-flanger.76166/>
- Swell Amps Circuit Bench, "Deluxe Electric Mistress 1978" (part-by-part
  analysis: 741 + 4558 path, 15 Hz/48 Hz highpasses, pre/de-emphasis,
  0.63 mixer, 0.84 feedback trim, ~13 dB peaks, 0.05–12 Hz LFO).
  <https://bench.swellamps.com/flanger-bbd-1978>
- EHX Deluxe Electric Mistress manual (self-oscillation at COLOR max,
  flanged/dry outputs, 9 V boosted XO).
  <https://www.ehx.com/wp-content/uploads/2021/01/deluxe-electric-mistress-manual.pdf>
- EHX Stereo Electric Mistress manual and product page (digital, flanger +
  chorus, shared rate, matrix below 10 o'clock, two outputs).
  <https://www.ehx.com/wp-content/uploads/2021/01/stereo-electric-mistress-manual.pdf>
- PastFX Elastic Mattress / Deluxe Elastic Mattress manuals (Blend, Level,
  Bright, Bass cut, ± feedback, 70s/80s voicing, stereo out).
  <https://pastfx.com/>
- Madbean Current Lover 2024 build doc ("9 V Deluxe" schematic, MN3007/
  MN3207, FDBK/VOL, trimmers).
  <https://www.madbeanpedals.com/projects/_folders/FilterMod/pdf/CurrentLover24.pdf>
- Drifttone, "EHX Deluxe Electric Mistress: Squealing on Color" (factory
  feedback trim set just below oscillation; COLOR is a 10 k linear pot).
  <https://drifttone.net/from-the-bench/ehx-electric-mistress-squeal>
- Retro-Sonic Flanger page (V2 18 V with reworked LFO/VCO); Tonepad Electric
  Mistress project (9 V V2-with-Deluxe-LFO design).
