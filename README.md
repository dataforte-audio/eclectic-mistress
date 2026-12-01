# Eclectic Mistress

<p align="center">
  <img src="screenshot.png" alt="Eclectic Mistress GUI" width="380">
</p>

Faust-based emulation of the **Electro-Harmonix Electric Mistress** family,
as an LV2 (with a modgui), VST3 and CLAP plugin and a standalone JACK app,
with a scalable GUI that recalls the original pedals. Mono in, stereo out.

The Electric Mistress is a bucket brigade delay (BBD) whose delay time is
swept by an LFO and mixed with the dry signal to form a swept comb filter.
The delayed signal is fed back through the COLOR pot to the input of the
gain stage, giving the iconic resonant "sucked-in" flanging sound.
It defined David Gilmour's tones from 1977 to 1983 (Animals tour, his 1978
solo album, The Wall tour, The Final Cut) and Andy Summers' sound with The
Police.

The plugin models four analog versions and adds an original modern mode:

| MODEL | Emulated circuit | Flange sweep | Filter Matrix | LFO | Feedback |
|---|---|---|---|---|---|
| 1976 18 V | standard V1–V5 (SAD1024A) | 1.2–10.7 ms | 1.2–10.7 ms | 0.067–8 Hz | 0.50 |
| 1979 mains | 1979 mains-powered big box, "Deluxe" V1–V3 (SAD1024A, 15 V) | 0.8–6 ms | 1–10 ms | 0.05–10 Hz | 0.84 |
| 1981 9 V | V6 (SAD1024A, 9 V, Deluxe LFO/VCO) | 0.8–7.2 ms | 0.8–7.2 ms | 0.047–10 Hz | 0.50 |
| 1999 reissue | V4/V5 reissue and XO (RD5106A) | 1.0–7.0 ms | 1.0–11.2 ms | 0.026–10 Hz | 0.80 |
| modern | original flanger + chorus, inspired by the digital Stereo Electric Mistress | 0.8–6 ms + 1–5 ms chorus tap | RATE below 3 sets the static delay | 0.05–10 Hz | 0.84 fixed |

## Signal path

Common structure, after the 1976 V2 circuit and Ralf Metzger's measurements of
a real 1977 V2
([Mistress Mystery Page](http://www.metzgerralf.de/elekt/stomp/mistress/index.shtml)):

```
in ──► HPF (300 Hz) ──► resonant comb ──► dry + delayed ──► LPF ──► tone ──► limiter
                                          ▲                          │
                                          └── saturating feedback ────┘
```

- **Resonant comb**: `v[n] = x[n] + g·sat(v[n-d])`. As in the circuit, the
  feedback enters the gain stage in front of the BBD. COLOR is a 10k linear
  pot dividing the BBD output, fed back to the input of the gain stage, so it
  is positive feedback. The maximum is model-specific: 0.5 on the standard V2
  (measured), ~0.84 on the 1979 big box (factory feedback trim; the EHX manual
  notes that COLOR at maximum can self-oscillate), 0.8 on the reissue.
- **Feedback saturator**: the BBD's limited swing is a soft clip inside the
  loop. It is transparent at normal levels and keeps the near-unity big-box
  feedback bounded. The old model's tanh sat *after* the mix and could not
  bound a loop gain near 1; it has moved into the loop.
- **LFO**: a triangle wave, as measured. RATE is a 1M reverse-log pot,
  modelled as an exponential law between each model's measured slowest sweep
  and its top speed. The V2 keeps 8 Hz (the existing judgement call that puts
  the EHX manual's rotating-speaker recipe at 6.6 Hz); the other models use
  10 Hz, the measured top of the big box.
- **Delay**: the LFO ramps between a fixed floor and a ceiling set by RANGE,
  and the VCO maps voltage onto delay. The 1979 big box has a **narrower LFO
  sweep (0.8–6 ms) than its Filter Matrix range (1–10 ms)**, because the LFO
  voltage is more limited than the Range/clock voltage; the model keeps the
  two ranges separate. The standard V2 and V6 use the same range in both
  modes; the reissue is 1.0–7.0 ms in flange mode and 1.0–11.2 ms in Matrix.
- **Filter Matrix**: the pedal's FLANGE / FILTER MATRIX switch stops the LFO,
  and RANGE then sets a static delay.
- **Tone**: the common input highpass is the existing V2 300 Hz voicing fit;
  each model adds a low shelf, a high shelf and an output lowpass fitted to
  Metzger's average frequency responses. The 1979 big box is fuller in the
  lows and darker at the very top than the V2; the V6 is darker and quieter;
  the reissue is darkest and slowest. These shelf corners and gains are
  **estimates** fitted to the average curves (see `plan/variants.md`), not
  measured transfer functions.
- **Level**: each model has its own small-signal gain and output ceiling. The
  V2 keeps its trademark volume drop; the big box is fuller; the V6 is
  quieter; VOLUME trims the result in dB.

### Modern mode

The 2007 Stereo Electric Mistress is a digital flanger/chorus, not a BBD
circuit, and no schematic is public. The plugin's **modern** position is an
original extension inspired by it, not an emulation:

- a second, shorter delay tap (1–5 ms, no feedback, same LFO) is the chorus;
- RATE is shared. Below 3/10 the LFO is stopped and RATE sets the static
  delays by hand, like the Stereo EM's Filter Matrix range;
- COLOR is the **flanger depth**, MIX is the **chorus depth** (the face prints
  "FLANGE DEPTH" and "CHORUS DEPTH" under them); the feedback is fixed at the
  model maximum;
- the MATRIX switch is ignored in this mode (RATE selects the static
  behaviour);
- RANGE sets the flange sweep width, an addition over the digital pedal.

### Stereo outputs

The pedal is mono in, stereo out. `out` is the main/mono output and keeps its
old symbol; `out_r` is the new second output, so existing pedalboards that
connect only `out` keep working. STEREO selects:

- **Mono**: both outputs carry the flanged mix.
- **Split**: `out` = flanged mix, `out_r` = the raw input inverted. This is the
  1979 unit's Flanged Out / Direct Out pair; the direct output is the input
  jack and is 180° out of phase with the flanged output, as measured on a
  Deluxe V2.
- **Wide**: `out` = dry + wet, `out_r` = dry − wet (the classic stereo-flange
  matrix; the mono sum is the gain-stage dry, up to the output limiter). In
  the modern mode the chorus voice is inverted on the right output.

## Controls

RATE, RANGE and COLOR are **pot positions**: 0–10 is the fraction of the
pot's clockwise travel, as on the pedal. Published settings for a real
Mistress can therefore be dialled in directly. Note that the vintage 18 V
pedals have their pots mounted at different angles, so translate clock
positions into fraction of travel first (see the presets).

| Port | Symbol   | Range    | Default | Meaning |
|------|----------|----------|---------|---------|
| 3    | `rate`   | 0–10     | 1.0     | LFO speed; model-specific min/max (V2 0.067–8 Hz, others up to 10 Hz) |
| 4    | `range`  | 0–10     | 9.2     | sweep width; in Filter Matrix the static delay; in modern the flange width |
| 5    | `color`  | 0–10     | 6.0     | analog: feedback 0…Gmax; modern: flanger depth |
| 6    | `mix`    | 0–100 %  | 100     | analog: wet/dry mix (not on the pedal); modern: chorus depth |
| 7    | `matrix` | toggle   | off     | FLANGE / FILTER MATRIX switch (ignored by modern) |
| 8    | `model`  | 0–4      | 0       | 1976 18 V / 1979 mains / 1981 9 V / 1999 reissue / modern |
| 9    | `volume` | −18…+12 dB | 0     | output trim (not on the pedal) |
| 10   | `stereo` | 0–2      | 0       | Mono / Split (flanged + inverted direct) / Wide (dry ± wet) |

The defaults are Gilmour's "10 o'clock" setting from The Wall tour on the
1976 model.

The 8 Hz V2 top speed is an estimate. The Deluxe big box measures up to
~10 Hz, and with 8 Hz the EHX manual's rotating-speaker recipe ("rate near
maximum", 97% in Metzger's diagrams) lands at 6.6 Hz, the speed of a Leslie's
fast rotor. The other models use their measured 10 Hz top.

## Presets

Documented V2 settings, read from Metzger's setting diagrams for the V2 and
the V5. The two versions mount their pots differently, but converted to
fraction of travel they agree within 5%; the presets use the average.
Song credits come from [gilmourish.com](https://www.gilmourish.com/?page_id=80)
(Gilmour) and Metzger (Summers).

| Preset | MODEL | RATE | RANGE | COLOR | Sweep |
|---|---|---|---|---|---|
| Gilmour, Animals tour 1977 (*Dogs*, *Pigs*): the "10 o'clock" setting | 1976 | 0.3 | 9.2 | 6.0 | 0.077 Hz, 1.2–9.9 ms |
| Gilmour, The Wall tour 1980–81 (*Comfortably Numb*, *Run Like Hell*): RATE about 22° faster | 1976 | 1.0 | 9.2 | 6.0 | 0.108 Hz, 1.2–9.9 ms |
| Andy Summers (*De Do Do Do, De Da Da Da*, *Driven to Tears*) | 1976 | 1.6 | 1.0 | 7.0 | 0.144 Hz, 1.2–2.6 ms |
| Rotating speaker (EHX manual: "rate near maximum, range near minimum, color approximately half-way") | 1976 | 9.6 | 2.0 | 4.2 | 6.6 Hz, 1.2–3.5 ms |

Model demonstrations and house settings:

| Preset | MODEL | Notes / source |
|---|---|---|
| 1979 mains – rotating speaker | 1979 | the Deluxe manual's recipe, converted to the model's ranges |
| 1979 mains – COLOR at maximum | 1979 | the manual notes COLOR at maximum can self-oscillate; house demonstration setting, volume backed off 6 dB |
| 1981 9 V – slow sweep, long range | 1981 | house setting over the measured V6 ranges |
| 1999 reissue – slow deep sweep | 1999 | house setting over the measured reissue ranges |
| Modern – chorus only | modern | flanger depth 0, chorus depth 60 |
| Modern – flange + chorus | modern | flanger depth 6, chorus depth 40 |
| Modern – static filter matrix | modern | RATE 1.5 freezes the LFO and sets a 3.4 ms delay |
| 1979 mains – split outputs | 1979 | flanged left, inverted direct input right (the unit's two output jacks) |
| Modern – wide chorus | modern | chorus only, dry ± wet between the outputs |

No artist settings are published for the V6 or the reissue, and the digital
Stereo EM has no published control values; those presets are house settings,
not transcriptions of an artist's board. Metzger's version-comparison
soundfile settings are not included as artist presets because the clock-face
conversion for those units is not documented precisely enough.

The table is data, not code: `presets/eclecticmistress.json` is the source of
truth (names, values, model, artist/song/sweep metadata). `make presets`
regenerates the checked-in `plugins/EclecticMistress/Presets.hpp`; the DPF
wrapper exposes those entries as programs, which DPF exports to LV2
`presets.ttl` and to VST3/CLAP. Adding or editing a preset means editing the
JSON and running `make presets` — no C++ changes.

## GUI

The face is our own big-box take on the late-1970s mains unit: a wide warm
silver box, four black knurled knobs (RATE, RANGE, COLOR, VOLUME), the
five-position MODEL selector engraved 76 / 79 / 81 / 99 / M, the
MONO / SPLIT / WIDE output switch, the FLANGE / FILTER MATRIX slide, a
chrome MIX knob, the LED and the footswitch.
The full model names are the host parameter labels (1976 18 V, 1979 mains,
1981 9 V, 1999 reissue, modern). In the modern mode the face's COLOR and MIX
labels are read as flanger and chorus depth. The footswitch toggles bypass.
The names and branding are our own.

- **Desktop** (LV2, VST3, CLAP, standalone): vector-drawn with cairo, so it
  scales cleanly to any size. Resize the window freely; the aspect ratio
  is kept and the host's HiDPI scale factor is honoured. Drag knobs up or
  down (Shift for fine control), use the mouse wheel, double-click to
  reset, click switches and the footswitch, and click the MODEL or STEREO
  selector to advance through the positions.
- **modgui**: `modgui/` is rendered from the same artwork
  (`make modgui`), with film-strip knobs, the five-frame MODEL strip and the
  switch, at 2x resolution for sharp display on high-DPI screens.

Linux GUIs are X11 (`ui:X11UI`). LV2 defines no Wayland UI type, so on
Wayland desktops plugin UIs run through XWayland, as in every LV2/VST3
host today.

House rule: **pedal-face UIs use cairo** (CPU raster, no OpenGL), so the
desktop UI, the modgui and the screenshots come from the same drawing code.

## Building

Built with [DPF](https://github.com/DISTRHO/DPF) (a git submodule): one
codebase gives an LV2 bundle (DSP and UI in separate binaries, plus the
modgui), a VST3, a CLAP and a standalone JACK app. It needs a C++
compiler; the UI also needs the cairo and X11 development headers, and is
skipped automatically if they are missing.

```
git submodule update --init --recursive
make                # all formats into bin/
make NOUI=true      # DSP only (build hosts without cairo/X11)
make install        # LV2 bundle into /usr/lib/lv2 (INSTALL_DIR=...)
make install-all    # + VST3, CLAP and the JACK app (VST3_DIR, CLAP_DIR, BIN_DIR)
make test-all       # DSP, CLAP, UI (Xvfb) and modgui (headless Chrome) tests
make dsp            # regenerate src/eclecticmistress.cc from the .dsp
make modgui         # re-render modgui/ from the artwork
make presets        # regenerate the program table from presets/*.json
```

The DSP is written in [Faust](https://faust.grame.fr) (`src/eclecticmistress.dsp`)
in the same spirit as Guitarix's plugins. The checked-in
`src/eclecticmistress.cc` was generated from it with the Guitarix `dsp2cc`
tool (`--init-type=plugin-lv2`), and the DPF plugin class binds its
controls by the `PortIndex` enum. Presets are DPF programs, exported to LV2
`presets.ttl` and to VST3/CLAP from the same list.

The LV2 URI, the audio port symbols `in`/`out` and the existing parameter
symbols `rate`…`matrix` are unchanged, so existing pedalboards keep working.
`out_r` is a new second output; `model`, `volume` and `stereo` are appended
after the old parameters; the bypass port moves to the end. Program 0 stays
the 1976 V2 default (mono).

## Layout

```
src/eclecticmistress.dsp            Faust DSP source (authoritative)
src/eclecticmistress.cc             generated DSP class ('make dsp')
src/eclecticmistress.h, em_glue.h   PortIndex enum, glue for the generated class
plugins/EclecticMistress/           DPF plugin: info, plugin class, UI, artwork
  Artwork.hpp                       the pedal, drawn with cairo (shared by both GUIs)
tools/render_modgui.cpp             renders modgui/ (images, HTML, CSS) from the artwork
modgui/                             generated modgui (checked in)
presets/eclecticmistress.json       preset data (the source of truth)
tools/gen_presets.py                regenerates plugins/EclecticMistress/Presets.hpp
plan/variants.md                    the variant study (sources, model table, estimates)
tests/em_test.c                     LV2 DSP tests (per-model delay/feedback/rate, bypass)
tests/ui_test.c                     X11/XTest UI test host (run under Xvfb)
tests/modgui_check.py               modgui vs artwork in headless Chrome
tests/clap_check.c                  CLAP smoke test
dpf/                                DPF submodule
```

## Sources

- Ralf Metzger, *The Electric Mistress Mystery Page*: version index, history,
  how-it-works, VCO/LFO/frequency-response measurements, and the schematics
  for the standard V2–V6 and Deluxe V1–V5.
  <http://www.metzgerralf.de/elekt/stomp/mistress/>
- Fractal Audio forum, "MOAEE – Electric Mistress Flanger": a Deluxe V2
  measured at 0.8–6 ms (flange) and 1–10 ms (Filter Matrix), 0.07–10 Hz, with
  the flanged/direct outputs out of phase.
  <https://forum.fractalaudio.com/threads/moaee-electric-mistress-flanger.76166/>
- Swell Amps Circuit Bench, "Deluxe Electric Mistress 1978": a part-by-part
  analysis of the 741 + 4558 path, 15/48 Hz highpasses, pre/de-emphasis,
  0.63 mixer, 0.84 feedback trim and 0.05–12 Hz LFO.
  <https://bench.swellamps.com/flanger-bbd-1978>
- EHX Deluxe Electric Mistress manual (self-oscillation at COLOR maximum,
  flanged/dry outputs) and Stereo Electric Mistress manual (digital flanger +
  chorus, shared rate, matrix below 10 o'clock, two outputs).
- PastFX Elastic Mattress / Deluxe Elastic Mattress manuals (Blend, Level,
  Bright, Bass cut, ± feedback, 70s/80s voicing, stereo out) and the Madbean
  Current Lover 2024 build doc (the "9 V Deluxe" DIY schematic) were used to
  map the clones onto the four circuit families; none of their trademarked
  names appears in the plugin.

## License

GPL-2.0-or-later (see LICENSE).
