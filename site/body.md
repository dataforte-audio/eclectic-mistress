A bucket-brigade delay whose delay time is swept by an LFO and mixed with the
dry signal: the comb filter that defines the Electric Mistress. The delayed
signal is fed back through the COLOR pot to the input of the gain stage,
giving the resonant "sucked-in" flanging that defined David Gilmour's tones
from 1977 to 1983 (*Animals* tour, his 1978 solo album, *The Wall* tour,
*The Final Cut*) and Andy Summers' sound with The Police. Mono in, stereo out.

The plugin models four analog versions and adds an original modern mode:

| MODEL | Emulated circuit | Flange sweep | Filter Matrix | LFO | Feedback |
|---|---|---|---|---|---|
| 1976 18 V | standard V1–V5 (SAD1024A) | 1.2–10.7 ms | 1.2–10.7 ms | 0.067–8 Hz | 0.50 |
| 1979 mains | mains-powered big box, "Deluxe" V1–V3 (SAD1024A, 15 V) | 0.8–6 ms | 1–10 ms | 0.05–10 Hz | 0.84 |
| 1981 9 V | V6 (SAD1024A, 9 V, Deluxe LFO/VCO) | 0.8–7.2 ms | 0.8–7.2 ms | 0.047–10 Hz | 0.50 |
| 1999 reissue | V4/V5 reissue and XO (RD5106A) | 1.0–7.0 ms | 1.0–11.2 ms | 0.026–10 Hz | 0.80 |
| modern | original flanger + chorus, inspired by the digital Stereo Electric Mistress | 0.8–6 ms + 1–5 ms chorus tap | RATE below 3 sets the static delay | 0.05–10 Hz | 0.84 fixed |

RATE, RANGE and COLOR are 0–10 pot positions, as printed on the pedal, so a
setting from a magazine or a pedalboard photograph maps 1:1 once the clock
position is converted to fraction of travel — the 18 V pedals mount their pots
at different angles.

## Signal path

```
in ──► HPF (300 Hz) ──► resonant comb ──► dry + delayed ──► LPF ──► tone ──► limiter
                                          ▲                          │
                                          └── saturating feedback ────┘
```

The comb is `v[n] = x[n] + g·sat(v[n−d])`: as in the circuit, the feedback
enters the gain stage in front of the BBD, and COLOR is the pot that divides
the BBD output on its way back, so it is positive feedback. The maximum is
model-specific — 0.5 on the standard V2 (measured), about 0.84 on the 1979 big
box, 0.8 on the reissue — and the BBD's limited swing is the soft clip inside
the loop that keeps a near-unity feedback bounded. The FLANGE / FILTER MATRIX
switch stops the LFO, and RANGE then sets a static delay.

## Presets

The thirteen settings above are documented ones: Metzger's Mistress Mystery
Page measurements, the Gilmour settings that circulate on gilmourish, and the
sweep behind Andy Summers' chorus-era sound. None are guesses, and each is
rendered at its stored settings.

## Deviations

The LFO, the BBD clock law and the anti-aliasing filters are fitted to
measurements of a real 1977 V2; the input pre-emphasis and the output
de-emphasis are linear stages solved symbolically rather than taken from the
schematic's nominal values. The per-model tone shelves are estimates fitted to
Metzger's average responses, the modern mode is an original extension (the
2007 Stereo Electric Mistress is digital and undocumented), and deep BBD
saturation is approximated by a soft clip. The repository README lists every
deviation.
