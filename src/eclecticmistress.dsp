declare id "eclecticmistress";
declare name "Eclectic Mistress";
declare category "Modulation";
declare author "Dataforte";
declare license "GPL-2.0-or-later";
declare description "Emulation of the Electro-Harmonix Electric Mistress family: the 1976 18 V flanger (V2), the 1979 mains-powered big box (Deluxe V2/V3), the 1981 9 V version (V6) and the 1999 RD5106A reissue (V4/V5 and XO), plus an original modern flanger/chorus mode. A bucket-brigade delay is swept by an LFO and mixed with the dry signal to form a swept comb filter with resonant feedback (COLOR). Each model uses its measured delay range, LFO range, feedback headroom and tone shaping. Controls are pot positions (0..10) as on the pedal; FLANGE/FILTER MATRIX switch; MODEL selects the circuit; VOLUME is an output trim. The modern mode adds a second chorus tap and is an original extension, not a model of the digital Stereo Electric Mistress.";

import("stdfaust.lib");

// 5-way selector: select2(cond, falseCase, trueCase) returns trueCase
// when cond is true, so the outer call returns a0 for model 0.
sel5(m, a0, a1, a2, a3, a4) =
    select2(m == 0,
        select2(m == 1,
            select2(m == 2,
                select2(m == 3, a4, a3),
                a2),
            a1),
        a0);

// ====================================================================
//  Models
// ====================================================================
// 0 = 1976 18 V (standard V1-V5)
// 1 = 1979 mains big box (Deluxe V1-V3, SAD1024A)
// 2 = 1981 9 V (V6)
// 3 = 1999 reissue (Deluxe V4/V5 and XO, RD5106A)
// 4 = modern (original flanger + chorus, inspired by the digital
//     Stereo Electric Mistress; not a circuit model)
//
// Labels are descriptive, not Electro-Harmonix product names.
model  = nentry("model[name:MODEL]", 0, 0, 4, 1);
volume = hslider("volume[name:VOLUME]", 0, -18, 12, 0.1) : si.smooth(0.999);
stereo = nentry("stereo[name:STEREO]", 0, 0, 2, 1);

// ====================================================================
//  Constants
// ====================================================================
// The longest delay of any model is the reissue's 11.2 ms Filter
// Matrix setting; size every delay line from 12 ms.
D_MAX = 0.0120;
D_CH_MAX = 0.0050;   // chorus tap (modern mode)

// The common input highpass is the V2 model's effective 300 Hz tone
// fit. It is intentionally shared: the per-model differences are then
// carried by the low/high shelves below, which are fitted to Metzger's
// average frequency responses. (The literal input coupling caps are
// 15-48 Hz; the 300 Hz value is the existing, approved V2 voicing.)
F_HP = 300.0;
W_MIN = 0.05;    // sweep width fraction with RANGE fully CCW

// Per-model tables. Delay/LFO/feedback are anchored to measurements;
// tone shelves, gains and limits are estimates fitted to the measured
// average responses (see plan/variants.md and the README).
//
// Delays: flange / Filter Matrix. The 1979 big box has a narrower LFO
// sweep (0.8-6 ms) than its Filter Matrix range (1-10 ms).
D_LO_F = sel5(model, 0.0012, 0.0008, 0.0008, 0.0010, 0.0008);
D_HI_F = sel5(model, 0.0107, 0.0060, 0.0072, 0.0070, 0.0060);
D_LO_M = sel5(model, 0.0012, 0.0010, 0.0008, 0.0010, 0.0008);
D_HI_M = sel5(model, 0.0107, 0.0100, 0.0072, 0.0112, 0.0060);

// LFO: slowest measured sweep of each unit; the fast end is an
// estimate (8 Hz kept for the V2 to preserve the existing presets).
F_MIN = sel5(model, 0.067, 0.050, 0.047, 0.026, 0.050);
F_MAX = sel5(model, 8.0, 10.0, 10.0, 10.0, 10.0);

// Feedback maximum with COLOR fully clockwise. 0.5 on the standard
// V2 (measured); ~0.84 on the big box (factory feedback trim; the
// manual notes COLOR at maximum can self-oscillate), kept just below
// unity here so the loop is always bounded.
G_MAX = sel5(model, 0.50, 0.84, 0.50, 0.80, 0.84);

// BBD/output headroom and makeup gain. The output limiter is
// LIMIT * tanh(GAIN*x/LIMIT): GAIN is the small-signal gain, LIMIT the
// ceiling. For the V2 this is exactly 0.5*tanh(x), the previous model.
GAIN  = sel5(model, 0.50, 0.63, 0.32, 0.45, 0.63);
LIMIT = sel5(model, 0.50, 1.00, 0.60, 0.90, 1.50);
FB_LIM = sel5(model, 2.5, 1.5, 1.5, 1.8, 1.5);   // BBD swing (estimate)

// Output lowpass and tone shelves (estimates fitted to the measured
// average responses, relative to the V2 voicing).
F_LP = sel5(model, 6000.0, 10000.0, 6000.0, 5000.0, 8000.0);
LS_G = sel5(model, 0.0, 5.0, 4.0, 4.0, 5.0);      // low shelf, dB
LS_F = sel5(model, 500.0, 700.0, 250.0, 1200.0, 800.0);
HS_G = sel5(model, 0.0, 0.0, -6.0, -8.0, 0.0);    // high shelf, dB
HS_F = sel5(model, 2000.0, 2000.0, 2000.0, 6000.0, 2000.0);

CH_GAIN = 0.5;   // chorus tap level in the modern mode

// ====================================================================
//  Controls
// ====================================================================
// RATE, RANGE and COLOR are pot positions, 0..10 = fraction of the
// pot's travel clockwise, as on the pedal. Defaults: the Gilmour
// "10 o'clock" setting (Wall tour), see bundle presets.

// RATE: 1M reverse-log pot in the LFO timing -> exponential speed law.
rate  = hslider("rate[name:RATE]", 1.0, 0.0, 10.0, 0.1) : si.smooth(0.999);

// RANGE: 100k linear pot on the LFO's upper threshold. In Filter
// Matrix mode it sets the static delay instead.
range = hslider("range[name:RANGE]", 9.2, 0.0, 10.0, 0.1) : si.smooth(0.999);

// COLOR: 10k linear pot dividing the BBD output fed back to the
// input: positive feedback, 0..G_MAX. In the modern mode COLOR is the
// flanger depth instead (the feedback is fixed at the model's maximum).
color = hslider("color[name:COLOR]", 6.0, 0.0, 10.0, 0.1) : si.smooth(0.999);

// MIX: wet/dry mix (added convenience; the pedal has no mix control).
// In the modern mode MIX is the chorus depth.
mix   = hslider("mix[name:MIX]", 100.0, 0.0, 100.0, 1.0) : si.smooth(0.999);

// FLANGE / FILTER MATRIX switch: 1 stops the LFO; RANGE then tunes a
// fixed comb ("chimes" in the EHX manual). Ignored by the modern mode,
// where the low end of RATE selects the static (matrix) behaviour.
matrix = checkbox("matrix[name:MATRIX]");

isModern = (model == 4);
rateStatic = isModern & (rate < 3.0);

// Analog models: exponential rate law over the whole knob.
// Modern: below 3 the LFO is stopped (RATE sets the static delay), from
// 3 to 10 the rate follows the same exponential law.
f_lfo = select2(isModern,
                F_MIN * pow(F_MAX/F_MIN, rate/10),
                select2(rateStatic, F_MIN * pow(F_MAX/F_MIN, max(0.0, (rate - 3.0))/7.0), 0.0));

w     = W_MIN + (1 - W_MIN)*range/10;
fbg   = select2(isModern, G_MAX*color/10, G_MAX);

// ====================================================================
//  LFO
// ====================================================================
// The Electric Mistress LFO is a two-comparator flip-flop ramp that
// charges and discharges a capacitor, i.e. a triangle wave (measured).
// Phase is accumulated (and wrapped) so that rate changes glide.
ph = phnode ~ _ with {
    phnode(p) = ma.decimal(p + f_lfo/ma.SR);
};

tri = 1 - abs(2*ph - 1);
// second phase for the modern chorus tap (90 degrees offset)
triCh = 1 - abs(2*ma.decimal(ph + 0.25) - 1);

// ====================================================================
//  Delay time
// ====================================================================
// Delay is proportional to the LFO voltage (linear VCO). Flange mode:
// the triangle sweeps from D_LO up to D_LO + w*(D_HI - D_LO). Filter
// Matrix: RANGE sets the delay directly over D_LO .. D_HI. The modern
// mode uses the flange range for both, and RATE < 3 selects the static
// position over 0..3.
posAnalog = select2(matrix, tri*w, range/10);
posModern = select2(rateStatic, tri*w, min(1.0, rate/3.0));
pos = select2(isModern, posAnalog, posModern);

d_lo = select2(isModern, select2(matrix, D_LO_F, D_LO_M), D_LO_F);
d_hi = select2(isModern, select2(matrix, D_HI_F, D_HI_M), D_HI_F);
d_s = (d_lo + pos*(d_hi - d_lo))*ma.SR;

// Modern chorus tap: 1-5 ms, same LFO, offset phase.
d_ch = (0.001 + 0.004*triCh)*ma.SR;

// ====================================================================
//  Resonant comb filter
// ====================================================================
// In the circuit the delayed signal is fed back through the COLOR pot
// to the input of the gain stage, so the comb is formed at the input
// of the delay:
//
//     v[n] = x[n] + g * sat(v[n-d])
//
// The BBD delay is inherently discrete (whole stages), so the feedback
// path uses an integer delay; the dry-plus-delayed sum below uses a
// fractional delay for a smooth sweep. The saturator models the BBD's
// limited swing: it is transparent at normal levels and keeps the
// near-unity big-box feedback bounded (COLOR at maximum rings and,
// with a hotter feedback trim, self-oscillates on the hardware).
comb(x) = fbnode ~ _ with {
    dmax  = int(D_MAX*ma.SR) + 2;
    d_int = max(1, int(round(d_s)));
    fbnode(p) = x + (p : de.delay(dmax, d_int - 1) : satfb : *(fbg));
    satfb(u) = FB_LIM * ma.tanh(u/FB_LIM);
};

// ====================================================================
//  Effect body
// ====================================================================
// Input highpass -> comb -> dry + delayed (fl) or dry - delayed (fr)
// sum (fractional delay) -> response-restoration lowpass -> per-model
// tone shelves -> normalize the 2x sum and gently saturate the gain
// stage. The two sums share the same structure; each is its own chain
// (the comb is stateful, and Faust duplicates a definition used twice).
HP(x) = x : fi.highpass(2, F_HP);
LP(x) = select2(model == 3, x : fi.lowpass(2,F_LP), x : fi.lowpass(4,F_LP));
TONE(x) = select2(model == 0, x,
                  x : fi.lowshelf(2, LS_G, LS_F) : fi.highshelf(2, HS_G, HS_F));
FD_LEN = int(D_MAX*ma.SR) + 1;

flangeL(x) = x : HP : comb :
             (_ <: _, (_ : de.fdelay(FD_LEN, d_s)) : +) : LP : TONE;
flangeR(x) = x : HP : comb :
             (_ <: _, (_ : de.fdelay(FD_LEN, d_s)) : -) : LP : TONE;

outlim(x) = LIMIT * ma.tanh(GAIN*x/LIMIT);

// Modern chorus voice: the same input through a short modulated delay,
// no feedback.
chorusOut(x) = x : fi.highpass(2,F_HP) : chdel :
               fi.lowpass(2, 6000) : *(CH_GAIN) with {
    chlen = int(D_CH_MAX*ma.SR) + 1;
    chdel(y) = de.fdelay(chlen, d_ch, y);
};

// ====================================================================
//  Process
// ====================================================================
// Mono in, stereo out. The DSP is compiled as a 2-in/2-out class so the
// DPF wrapper can drive it from the mono input port (it feeds the same
// signal to both channels, averaged here). MONO sends the same flange
// to both outputs; SPLIT sends the 1979 unit's flanged/direct pair
// (the direct output is the raw input, 180 degrees out of phase);
// WIDE sends dry+wet and dry-wet (the classic stereo-flange matrix).
process = sum2 : pdm with {
    pdm(x) = lOut, rOut with {
        fxl = outlim(flangeL(x));
        fxr = outlim(flangeR(x));

        analogL = x*(1 - mix/100) + fxl*(mix/100);
        analogR = x*(1 - mix/100) + fxr*(mix/100);
        modernL = x + (color/10)*(fxl - x) + (mix/100)*chorusOut(x);
        modernR = x + (color/10)*(fxr - x) - (mix/100)*chorusOut(x);

        l0 = select2(isModern, analogL, LIMIT * ma.tanh(modernL/LIMIT));
        rWide = select2(isModern, analogR, LIMIT * ma.tanh(modernR/LIMIT));

        sel = int(stereo + 0.5);
        r0 = select2(sel == 2, select2(sel == 1, l0, -x), rWide);

        vol = pow(10.0, volume/20.0);
        lOut = l0 * vol;
        rOut = r0 * vol;
    };
};

sum2(x, y) = 0.5*(x + y);
