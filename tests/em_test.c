/*
 * Eclectic Mistress - LV2 test harness
 *
 * Loads the plugin with the raw LV2 C API, exercises the DSP with a few
 * control/audio scenarios and checks the results against the measured
 * behaviour of the Electric Mistress models that the DSP encodes.
 *
 * Usage: ./em_test /path/to/eclecticmistress.lv2/eclecticmistress.so
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <dlfcn.h>

#include "lv2host.h"

typedef struct _LV2_Descriptor LV2_Descriptor;
typedef void *LV2_Handle;

struct _LV2_Descriptor {
  const char *plugin_uri;
  LV2_Handle (*instantiate)(const LV2_Descriptor *, double, const char *,
                            const void *const *);
  void (*connect_port)(LV2_Handle, unsigned int, void *);
  void (*activate)(LV2_Handle);
  void (*run)(LV2_Handle, unsigned int);
  void (*deactivate)(LV2_Handle);
  void (*cleanup)(LV2_Handle);
  void *reserved;
};

/* DPF port layout: audio in, audio out L/R, parameters, lv2:enabled */
enum { RATE, RANGE, COLOR, MIX, MATRIX, MODEL, VOLUME, STEREO, NCTRL };
#define P_IN      0
#define P_OUT     1
#define P_OUT_R   2
#define P_CTRL0   3
#define P_ENABLED (P_CTRL0 + NCTRL)

/* model constants (must match src/eclecticmistress.dsp) */
static const double D_LO_F[5] = { 1.2e-3, 0.8e-3, 0.8e-3, 1.0e-3, 0.8e-3 };
static const double D_HI_F[5] = { 10.7e-3, 6.0e-3, 7.2e-3, 7.0e-3, 6.0e-3 };
static const double D_LO_M[5] = { 1.2e-3, 1.0e-3, 0.8e-3, 1.0e-3, 0.8e-3 };
static const double D_HI_M[5] = { 10.7e-3, 10.0e-3, 7.2e-3, 11.2e-3, 6.0e-3 };
static const double G_MAX[5]  = { 0.50, 0.84, 0.50, 0.80, 0.84 };
static const char* MODEL_NAME[5] = { "1976 18 V", "1979 mains", "1981 9 V",
                                     "1999 reissue", "modern" };

#define BLOCK 1024

static int failures = 0;
static const LV2_Descriptor *desc;
static float ctrl[NCTRL];
static float enabled = 1.0f;
static float in[BLOCK], out[BLOCK], outR[BLOCK];

static void
check(int ok, const char *msg)
{
  printf("%s: %s\n", ok ? "PASS" : "FAIL", msg);
  if (!ok)
    ++failures;
}

static void
defaults(void)
{
  ctrl[RATE] = 1.0f; ctrl[RANGE] = 9.2f; ctrl[COLOR] = 6.0f;
  ctrl[MIX] = 100.0f; ctrl[MATRIX] = 0.0f;
  ctrl[MODEL] = 0.0f; ctrl[VOLUME] = 0.0f; ctrl[STEREO] = 0.0f;
}

static LV2_Handle
open_plugin(double sr)
{
  LV2_Handle h = desc->instantiate(desc, sr, NULL,
                                   (const void *const *)host_get_features(BLOCK));
  if (!h)
    return NULL;
  for (int i = 0; i < NCTRL; ++i)
    desc->connect_port(h, P_CTRL0 + i, &ctrl[i]);
  enabled = 1.0f;
  desc->connect_port(h, P_ENABLED, &enabled);
  desc->connect_port(h, P_OUT, out);
  desc->connect_port(h, P_OUT_R, outR);
  desc->connect_port(h, P_IN, in);
  desc->activate(h);
  return h;
}

static void
close_plugin(LV2_Handle h)
{
  desc->deactivate(h);
  desc->cleanup(h);
}

/* Render `total` samples of `sig` through `h` in fixed BLOCK chunks
   (pat == NULL) or in the repeating block-size pattern `pat`. A host may
   run in freewheeling/offline mode and pick any block size, so the output
   must not depend on the chunking. */
static void
render_blockpattern(LV2_Handle h, const float *sig, float *dstL, float *dstR,
                    int total, const int *pat, int npat)
{
  int pos = 0, k = 0;
  while (pos < total) {
    int n = pat ? pat[k++ % npat] : BLOCK;
    if (n > total - pos)
      n = total - pos;
    memcpy(in, sig + pos, (size_t)n * sizeof(float));
    desc->run(h, (uint32_t)n);
    memcpy(dstL + pos, out, (size_t)n * sizeof(float));
    memcpy(dstR + pos, outR, (size_t)n * sizeof(float));
    pos += n;
  }
}

/* Run a sine for `secs` seconds (control smoothing and filters settle),
   return the output rms over the last block; *finite reports NaN/Inf. */
static double
sine_rms(LV2_Handle h, double sr, double freq, double amp, double secs,
         int *finite)
{
  static long phase = 0;
  int nblocks = (int)(secs * sr / BLOCK) + 1;
  double acc = 0;
  *finite = 1;
  for (int b = 0; b < nblocks; ++b) {
    for (int i = 0; i < BLOCK; ++i, ++phase)
      in[i] = (float)(amp * sin(2.0 * M_PI * freq * phase / sr));
    desc->run(h, BLOCK);
    for (int i = 0; i < BLOCK; ++i)
      if (!isfinite(out[i]))
        *finite = 0;
  }
  for (int i = 0; i < BLOCK; ++i)
    acc += (double)out[i] * out[i];
  return sqrt(acc / BLOCK);
}

static double
last_rms(const float* buf)
{
  double acc = 0;
  for (int i = 0; i < BLOCK; ++i)
    acc += (double)buf[i] * buf[i];
  return sqrt(acc / BLOCK);
}

static double
db(double x)
{
  return 20.0 * log10(x + 1e-30);
}

int
main(int argc, char **argv)
{
  if (argc < 2) {
    fprintf(stderr, "usage: %s plugin.so\n", argv[0]);
    return 1;
  }
  void *lib = dlopen(argv[1], RTLD_NOW);
  if (!lib) {
    fprintf(stderr, "cannot dlopen %s: %s\n", argv[1], dlerror());
    return 1;
  }
  const LV2_Descriptor *(*desc_fn)(unsigned int) =
    (const LV2_Descriptor * (*)(unsigned int)) dlsym(lib, "lv2_descriptor");
  desc = desc_fn ? desc_fn(0) : NULL;
  check(desc != NULL && desc->plugin_uri != NULL, "lv2_descriptor(0)");
  if (!desc)
    return 1;

  const double SR = 48000;
  int fin;
  double r, r1, r2;
  char msg[200];

  defaults();
  LV2_Handle h = open_plugin(SR);
  check(h != NULL, "instantiate @48k");
  if (!h)
    return 1;

  /* --- mix = 0 must bypass (output == input) ----------------------- */
  ctrl[MIX] = 0;
  sine_rms(h, SR, 1000, 0.5, 0.5, &fin);
  double maxdiff = 0;
  for (int i = 0; i < BLOCK; ++i)
    maxdiff = fmax(maxdiff, fabs((double)out[i] - in[i]));
  check(maxdiff < 1e-6, "mix=0 bypass (max |out-in| < 1e-6)");
  defaults();

  /* --- defaults: sane level ---------------------------------------- */
  r = sine_rms(h, SR, 1000, 0.5, 1.0, &fin);
  check(fin && r > 0.01 && r < 2.0, "defaults: finite, sensible level");
  printf("      rms(defaults) = %.4f\n", r);

  /* --- each model: sane level --------------------------------------- */
  for (int m = 0; m < 5; ++m) {
    defaults();
    ctrl[MODEL] = (float)m;
    r = sine_rms(h, SR, 1000, 0.2, 1.0, &fin);
    snprintf(msg, sizeof msg, "%s: finite, sensible level (rms %.3f)",
             MODEL_NAME[m], r);
    check(fin && r > 0.005 && r < 1.5, msg);
  }
  defaults();

  /* --- Filter Matrix delay law per model ---------------------------- */
  /* With COLOR 0 the comb is dry + delayed: notches at (k+1/2)/d, peaks
     at k/d. Check a notch/peak pair inside the passband for a mid RANGE
     setting of each model. The modern mode uses the flange range. */
  /* The modern mode has a fixed 0.84 feedback and COLOR is the depth,
     so its comb has no clean nulls; its delay range is covered by the
     level/static checks below. Test the four analog models here. */
  for (int m = 0; m < 4; ++m) {
    defaults();
    ctrl[MODEL] = (float)m;
    ctrl[MATRIX] = 1.0f;
    ctrl[COLOR] = 0.0f;
    ctrl[RANGE] = 5.0f;
    double d = D_LO_M[m] + 0.5 * (D_HI_M[m] - D_LO_M[m]);
    int n = (int)ceil(1200.0 * d - 0.5);
    double f_notch = (n + 0.5) / d, f_peak = (n + 1) / d;
    double rn = sine_rms(h, SR, f_notch, 0.02, 1.0, &fin);
    double rp = sine_rms(h, SR, f_peak, 0.02, 1.0, &fin);
    snprintf(msg, sizeof msg,
             "%s matrix d=%.2f ms: notch %.0f Hz %.1f dB below peak %.0f Hz (peak gain %.1f dB)",
             MODEL_NAME[m], d * 1e3, f_notch, db(rp / rn), f_peak, db(rp / 0.02));
    check(fin && db(rp / rn) > 12, msg);
  }
  defaults();

  /* --- COLOR: positive feedback, per-model maximum ------------------ */
  for (int m = 0; m < 4; ++m) {
    defaults();
    ctrl[MODEL] = (float)m;
    ctrl[MATRIX] = 1.0f;
    ctrl[RANGE] = 5.0f;
    double d = D_LO_M[m] + 0.5 * (D_HI_M[m] - D_LO_M[m]);
    int n = (int)ceil(1200.0 * d - 0.5);
    double f_pk = (n + 1) / d;
    ctrl[COLOR] = 0;
    r1 = sine_rms(h, SR, f_pk, 0.01, 1.0, &fin);
    ctrl[COLOR] = 10;
    r2 = sine_rms(h, SR, f_pk, 0.01, 1.0, &fin);
    double expect = -db(1.0 - G_MAX[m]);
    snprintf(msg, sizeof msg,
             "%s COLOR 10 lifts %.0f Hz by %+.2f dB (g=%.2f -> %+.2f dB)",
             MODEL_NAME[m], f_pk, db(r2 / r1), G_MAX[m], expect);
    check(fin && fabs(db(r2 / r1) - expect) < 3.0, msg);
  }
  defaults();

  /* --- modern mode: zero depths = dry, flange only, chorus only ----- */
  close_plugin(h);
  defaults();
  ctrl[MODEL] = 4;
  ctrl[COLOR] = 0;
  ctrl[MIX] = 0;
  h = open_plugin(SR);
  sine_rms(h, SR, 1000, 0.05, 1.5, &fin);
  maxdiff = 0;
  for (int i = 0; i < BLOCK; ++i)
    maxdiff = fmax(maxdiff, fabs((double)out[i] - in[i]));
  snprintf(msg, sizeof msg,
           "modern: flange=0 chorus=0 is dry (max |out-in| %.5f)",
           maxdiff);
  check(fin && maxdiff < 0.001, msg);

  ctrl[COLOR] = 10; ctrl[MIX] = 0; ctrl[RATE] = 10; ctrl[MATRIX] = 0;
  r = sine_rms(h, SR, 437, 0.2, 2.0, &fin);
  check(fin && r > 0.005 && r < 1.5, "modern flange: finite, sensible level");

  ctrl[COLOR] = 0; ctrl[MIX] = 100; ctrl[RATE] = 4;
  r = sine_rms(h, SR, 1000, 0.2, 2.0, &fin);
  check(fin && r > 0.005 && r < 1.5, "modern chorus: finite, sensible level");

  ctrl[COLOR] = 7; ctrl[MIX] = 0; ctrl[RATE] = 1.5; ctrl[MATRIX] = 0;
  r = sine_rms(h, SR, 437, 0.2, 2.0, &fin);
  check(fin && r > 0.005 && r < 1.5, "modern static (RATE<3): finite, sensible level");
  defaults();

  /* --- VOLUME trim -------------------------------------------------- */
  close_plugin(h);
  defaults();
  h = open_plugin(SR);
  r1 = sine_rms(h, SR, 1000, 0.2, 1.0, &fin);
  close_plugin(h);
  ctrl[VOLUME] = -18;
  h = open_plugin(SR);
  r2 = sine_rms(h, SR, 1000, 0.2, 1.0, &fin);
  close_plugin(h);
  snprintf(msg, sizeof msg, "VOLUME -18 dB: %.2f dB", db(r2 / r1));
  check(fin && fabs(db(r2 / r1) + 18.0) < 1.0, msg);
  ctrl[VOLUME] = 6;
  h = open_plugin(SR);
  r2 = sine_rms(h, SR, 1000, 0.2, 1.0, &fin);
  close_plugin(h);
  snprintf(msg, sizeof msg, "VOLUME +6 dB: %.2f dB", db(r2 / r1));
  check(fin && fabs(db(r2 / r1) - 6.0) < 1.0, msg);
  defaults();
  h = open_plugin(SR);

  /* --- stereo outputs ------------------------------------------------ */
  defaults();
  sine_rms(h, SR, 1000, 0.2, 1.0, &fin);
  double diffLR = 0;
  for (int i = 0; i < BLOCK; ++i)
    diffLR = fmax(diffLR, fabs((double)out[i] - outR[i]));
  check(fin && diffLR < 1e-6, "STEREO mono: both outputs identical");

  defaults();
  ctrl[STEREO] = 1;          // split: flanged left, raw inverted right
  ctrl[MATRIX] = 1; ctrl[COLOR] = 0;
  sine_rms(h, SR, 1000, 0.2, 1.0, &fin);
  double diffSplit = 0;
  for (int i = 0; i < BLOCK; ++i)
    diffSplit = fmax(diffSplit, fabs((double)outR[i] + in[i]));
  check(fin && diffSplit < 1e-6, "STEREO split: right = -input");

  defaults();
  ctrl[STEREO] = 2;          // wide: dry+wet / dry-wet
  ctrl[MATRIX] = 1; ctrl[COLOR] = 0;
  sine_rms(h, SR, 1000, 0.2, 1.0, &fin);
  double rl = last_rms(out), rr = last_rms(outR);
  check(fin && rl > 0.005 && rr > 0.005 && fabs(rl - rr) > 0.005,
        "STEREO wide: left and right differ");

  defaults();
  ctrl[MODEL] = 4; ctrl[STEREO] = 2; ctrl[RATE] = 4; ctrl[RANGE] = 2;
  ctrl[COLOR] = 0; ctrl[MIX] = 60;
  sine_rms(h, SR, 1000, 0.2, 2.0, &fin);
  rl = last_rms(out); rr = last_rms(outR);
  check(fin && rl > 0.005 && rr > 0.005 && fabs(rl - rr) > 0.002,
        "STEREO wide, modern chorus: left and right differ");

  defaults();

  /* --- extremes: max everything, each model ------------------------- */
  for (int m = 0; m < 5; ++m) {
    for (int mode = 0; mode < 2; ++mode) {
      defaults();
      ctrl[MODEL] = (float)m;
      ctrl[RATE] = 10; ctrl[RANGE] = 10; ctrl[COLOR] = 10;
      ctrl[MATRIX] = (float)mode;
      r = sine_rms(h, SR, 437, 0.9, 2.0, &fin);
      snprintf(msg, sizeof msg, "%s all max, %s: finite, bounded",
               MODEL_NAME[m], mode ? "matrix" : "flange");
      check(fin && r < 1.6, msg);
    }
  }
  defaults();

  /* --- bypass (lv2:enabled): click-free crossfade to exact dry -------- */
  /* Warm up engaged, then bypass. During the fade no sample step may
     exceed the larger of the wet and dry signals' own steady steps. */
  {
    long ph = 0;
    double wetstep = 0, drystep = 0, fadestep = 0, maxdiff2 = 0, prev = 0;
    enabled = 1.0f;
    for (int b = 0; b < 48; ++b) {
      for (int i = 0; i < BLOCK; ++i, ++ph)
        in[i] = (float)(0.5 * sin(2.0 * M_PI * 220.0 * ph / SR));
      desc->run(h, BLOCK);
      for (int i = 0; i < BLOCK; ++i) {
        if (b == 47 && i > 0)
          wetstep = fmax(wetstep, fabs(out[i] - out[i - 1]));
        if (i > 0 || b > 0)
          drystep = fmax(drystep, fabs(in[i] - (i ? in[i - 1] : in[i])));
      }
      prev = out[BLOCK - 1];
    }
    enabled = 0.0f;
    for (int b = 0; b < 4; ++b) {
      for (int i = 0; i < BLOCK; ++i, ++ph)
        in[i] = (float)(0.5 * sin(2.0 * M_PI * 220.0 * ph / SR));
      desc->run(h, BLOCK);
      for (int i = 0; i < BLOCK; ++i) {
        if (b < 2)
          fadestep = fmax(fadestep, fabs(out[i] - prev));
        prev = out[i];
        if (b >= 2)
          maxdiff2 = fmax(maxdiff2, fabs((double)out[i] - in[i]));
      }
    }
    snprintf(msg, sizeof msg,
             "bypass fade: max step %.4f (wet %.4f, dry %.4f): no click",
             fadestep, wetstep, drystep);
    check(fadestep <= 1.2 * fmax(wetstep, drystep), msg);
    check(maxdiff2 < 1e-6, "bypassed: output == input after the 10 ms fade");
    enabled = 1.0f;
    r = sine_rms(h, SR, 1000, 0.5, 0.5, &fin);
    check(fin && r > 0.01, "re-enabled: effect back");
  }
  defaults();

  /* --- long run with random controls and noise ----------------------- */
  int stable = 1;
  srand(1);
  for (int b = 0; b < 4096 && stable; ++b) {
    if (b % 16 == 0) {
      ctrl[RATE] = rand() % 101 / 10.0f;
      ctrl[RANGE] = rand() % 101 / 10.0f;
      ctrl[COLOR] = rand() % 101 / 10.0f;
      ctrl[MIX] = rand() % 101;
      ctrl[MATRIX] = rand() % 2;
      ctrl[MODEL] = rand() % 5;
      ctrl[VOLUME] = (rand() % 13) - 12;   // -12 .. 0 dB
      ctrl[STEREO] = rand() % 3;
    }
    for (int i = 0; i < BLOCK; ++i)
      in[i] = (rand() % 2001 / 1000.0f - 1.0f) * 0.8f;
    desc->run(h, BLOCK);
    for (int i = 0; i < BLOCK; ++i)
      if (!isfinite(out[i]) || fabsf(out[i]) > 2.0f)
        stable = 0;
  }
  check(stable, "4096 blocks noise + random controls: finite, bounded");
  close_plugin(h);

  /* --- other sample rates -------------------------------------------- */
  const double rates[] = { 44100, 88200, 96000, 192000 };
  for (int i = 0; i < 4; ++i) {
    defaults();
    LV2_Handle h2 = open_plugin(rates[i]);
    r = h2 ? sine_rms(h2, rates[i], 1000, 0.5, 1.0, &fin) : -1;
    snprintf(msg, sizeof msg, "@%.0f Hz: finite, sensible level (rms %.3f)",
             rates[i], r);
    check(h2 && fin && r > 0.01 && r < 2.0, msg);
    if (h2)
      close_plugin(h2);
  }

  /* --- the big-box reissue at a high rate (longest delay) ------------ */
  {
    defaults();
    ctrl[MODEL] = 3; ctrl[MATRIX] = 1; ctrl[RANGE] = 10; ctrl[COLOR] = 8;
    LV2_Handle h2 = open_plugin(192000);
    r = h2 ? sine_rms(h2, 192000, 500, 0.2, 1.0, &fin) : -1;
    check(h2 && fin && r > 0.005 && r < 2.0,
          "1999 reissue, matrix max @192k: finite, sensible level");
    if (h2)
      close_plugin(h2);
  }

  /* ---- freewheeling: block size must not change the output ----------- */
  {
    static float sig[4096], fL[4096], fR[4096], pL[4096], pR[4096];
    const int pat[] = { 1, 3, 7, 33, 2, BLOCK - 1, 5, BLOCK / 2 };
    char msg[160];
    for (int i = 0; i < 4096; ++i)
      sig[i] = (i == 0) ? 0.5f : (i == 700) ? -0.25f : 0.0f;
    defaults();
    LV2_Handle ha = open_plugin(48000.0);
    render_blockpattern(ha, sig, fL, fR, 4096, NULL, 0);
    close_plugin(ha);
    defaults();
    LV2_Handle hb = open_plugin(48000.0);
    render_blockpattern(hb, sig, pL, pR, 4096, pat,
                        (int)(sizeof pat / sizeof pat[0]));
    close_plugin(hb);
    double maxdiff = 0.0;
    for (int i = 0; i < 4096; ++i) {
      double d = fabs(fL[i] - pL[i]);
      if (d > maxdiff)
        maxdiff = d;
      d = fabs(fR[i] - pR[i]);
      if (d > maxdiff)
        maxdiff = d;
    }
    snprintf(msg, sizeof msg,
             "block size 1..%d does not change the output (maxdiff %.1e)",
             BLOCK, maxdiff);
    check(ha && hb && maxdiff < 1e-6, msg);
  }

  dlclose(lib);
  printf("\n%s (%d failure%s)\n", failures ? "TESTS FAILED" : "ALL TESTS PASSED",
         failures, failures == 1 ? "" : "s");
  return failures ? 1 : 0;
}
