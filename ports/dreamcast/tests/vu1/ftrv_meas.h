/* FTRV error measurement (host only, meshrun -DDC_VU1N_FTRV_MEAS): included by dc_vu1_native.c inside pass2_c's
 * non-library runs.  Per vertex it recomputes the clip transform the way the SH-4 exact kernel does (separately rounded
 * multiplies and adds, round to zero) and with three FTRV models, then the screen position, Z, ST, fog, the guard-band
 * decision and the backface (ADC) decision from each, the same formulas as pass2_c in RZ.  It also evaluates a sound
 * gate: per clip lane the bound E = 2^-17 * sum_j |M_ij v_j| on |ftrv - exact| (exact = the VU chain), propagated to
 * screen space; a vertex whose band compare or backface cross lies within its bound is "uncertain" (the batch would
 * run the exact path).  Models:
 *   0 float: ((m0 x + m1 y) + m2 z) + m3, IEEE single, round to nearest (an SSE dynarec's FTRV)
 *   1 double: the 4-term sum in double, rounded once to single (an accurate FTRV)
 *   2 hw: the products exact, aligned to the largest one's exponent and truncated to its 24-bit grid, summed, the result
 *     truncated to single (pessimistic reading of the SH-4 manual's FTRV / FIPR sequence: multiply, align, add,
 *     normalise / round) */
#include <xmmintrin.h>   /* MXCSR: meshrun runs in RZ + FTZ + DAZ there (vuref_fpu_mode); fegetround reads the x87 word */
#include <stdio.h>
#define FM_NM 3
typedef struct {
    long v, vb, band_flip, cull_flip, unsound, escaped, unc_band, unc_cull, unc_cull0, bunc0, vb0, xy16, z16, fog, st, batches, bunc;
    double dxy, dz, dst, ratio;            /* max |screen xy| px, |Z| GS units, ST relative, |ftrv - exact| / (S 2^-23) */
} fm_stat_t;
static fm_stat_t fm_st[FM_NM];
static const char *fm_name[FM_NM] = { "float RN", "double RN", "hw trunc" };
static struct {
    float ea0, ea1, eb0, eb1, cs;          /* exact history (screen x, y of the last two vertices), cullsign */
    float ma0[FM_NM], ma1[FM_NM], mb0[FM_NM], mb1[FM_NM], me_a[FM_NM], me_b[FM_NM];  /* model history, its screen bound */
    fm_stat_t t[FM_NM];                    /* this batch */
    int unc[FM_NM], unc0[FM_NM];        /* uncertain vertex in the batch; excluding cross == 0 from equal inputs */
    float pa[3], pb[3];                  /* input positions of the last two vertices */
} fm;
static float fm_rz(double s) { const unsigned m = _mm_getcsr(); _mm_setcsr(m | 0x6000u); volatile float r = (float)s; _mm_setcsr(m); return r; }
static float fm_hw(const float *m, const float *v) {
    double p[4]; int emax = -100000;
    for (int j = 0; j < 4; j++) { p[j] = (double)m[j] * (double)v[j]; if (p[j] != 0.0) { int e; frexp(p[j], &e); if (e > emax) emax = e; } }
    if (emax == -100000) return 0.0f;
    const double u = ldexp(1.0, emax - 24);
    double s = 0.0;
    for (int j = 0; j < 4; j++) s += trunc(p[j] / u) * u;
    return fm_rz(s);
}
static float fm_model(int k, const float *m, const float *v) {
    const unsigned rm = _mm_getcsr();
    volatile float r;
    _mm_setcsr(rm & ~0x6000u);            /* round to nearest */
    if (k == 0) { volatile float a = m[0] * v[0], b = m[1] * v[1], c = m[2] * v[2], d = m[3] * v[3]; volatile float s = a + b; s = s + c; s = s + d; r = s; }
    else if (k == 1) r = (float)((double)m[0] * v[0] + (double)m[1] * v[1] + (double)m[2] * v[2] + (double)m[3] * v[3]);
    else r = fm_hw(m, v);
    _mm_setcsr(rm);
    return r;
}
static __attribute__((noinline)) void fm_begin(const hist_t *h) {
    fm.ea0 = h->a0; fm.ea1 = h->a1; fm.eb0 = h->b0; fm.eb1 = h->b1; fm.cs = h->cs;
    for (int k = 0; k < FM_NM; k++) {
        fm.pa[0] = fm.pa[1] = fm.pa[2] = fm.pb[0] = fm.pb[1] = fm.pb[2] = __builtin_nanf("");   /* unknown: never equal */
        fm.ma0[k] = h->a0; fm.ma1[k] = h->a1; fm.mb0[k] = h->b0; fm.mb1[k] = h->b1; fm.me_a[k] = fm.me_b[k] = 0.0f;  /* exact */
        memset(&fm.t[k], 0, sizeof fm.t[k]); fm.unc[k] = fm.unc0[k] = 0;
    }
}
#define FM_MAX(a, b) do { if ((b) > (a)) (a) = (b); } while (0)
static __attribute__((noinline)) void fm_vert(const float *K, const float px, const float py, const float pz, const float u, const float t) {
    const float v[4] = { px, py, pz, 1.0f };
    const float g0 = K[29], h0 = K[30], g1 = K[31], h1 = K[32], g3 = K[33], h3 = K[34];
    float ce[4], S[4], E[4];
    const unsigned rm = _mm_getcsr();
    _mm_setcsr(rm | 0x6000u);             /* the SH-4 kernel's mode (meshrun runs in RZ + FTZ + DAZ already) */
    for (int i = 0; i < 4; i++) {
        const float M[4] = { K[KMVP(i, 0)], K[KMVP(i, 1)], K[KMVP(i, 2)], K[KMVP(i, 3)] };
        ce[i] = ((M[0] * px + M[1] * py) + M[2] * pz) + M[3];
        S[i] = (float)(fabs((double)M[0] * px) + fabs((double)M[1] * py) + fabs((double)M[2] * pz) + fabs((double)M[3]));
        E[i] = S[i] * 7.62939453125e-06f;   /* 2^-17 */
    }
    const float qe = 1.0f / ce[3];
    const float xe = ce[0] * K[24] * qe + K[25], ye = ce[1] * K[26] * qe + K[27], we = ce[3] * K[28];
    const float ze = ce[2] * K[35] * qe + K[36];
    const float se = (u * K[20] + K[21]) * qe, te = (t * K[22] + K[23]) * qe;
    const float fe = vmin(vmax(K[38] + K[37] * qe, 0.0f), 255.0f);
    const int be = g0 < xe && g1 < ye && g3 < we && xe < h0 && ye < h1 && we < h3;
    const float cs = -fm.cs;
    float cze = (fm.ea0 - fm.eb0) * (ye - fm.eb1); cze = cze - (xe - fm.eb0) * (fm.ea1 - fm.eb1);
    const int ade = cze * cs >= FMIN_N;
    for (int k = 0; k < FM_NM; k++) {
        fm_stat_t *st = &fm.t[k];
        float cm[4];
        for (int i = 0; i < 4; i++) {
            const float M[4] = { K[KMVP(i, 0)], K[KMVP(i, 1)], K[KMVP(i, 2)], K[KMVP(i, 3)] };
            cm[i] = fm_model(k, M, v);
            const double d = fabs((double)cm[i] - ce[i]);
            if (d > E[i]) st->unsound++;
            if (S[i] > 0) FM_MAX(st->ratio, d / (S[i] * 1.1920928955078125e-07));
        }
        const float qm = 1.0f / cm[3];
        const float xm = cm[0] * K[24] * qm + K[25], ym = cm[1] * K[26] * qm + K[27], wm = cm[3] * K[28];
        const float zm = cm[2] * K[35] * qm + K[36];
        const float sm = (u * K[20] + K[21]) * qm, tm = (t * K[22] + K[23]) * qm;
        const float fmg = vmin(vmax(K[38] + K[37] * qm, 0.0f), 255.0f);
        const int bm = g0 < xm && g1 < ym && g3 < wm && xm < h0 && ym < h1 && wm < h3;
        float czm = (fm.ma0[k] - fm.mb0[k]) * (ym - fm.mb1[k]); czm = czm - (xm - fm.mb0[k]) * (fm.ma1[k] - fm.mb1[k]);
        const int adm = czm * cs >= FMIN_N;
        /* the runtime gate, from model values only: screen bound e = |s| |q| (E0 + |c0 q| E3) (+1 % and 2^-20 px slack) */
        const double aq = fabs((double)qm);
        const double ex = (fabs((double)K[24]) * aq * (E[0] + fabs((double)cm[0] * qm) * E[3])) * 1.01 + 1e-6;
        const double ey = (fabs((double)K[26]) * aq * (E[1] + fabs((double)cm[1] * qm) * E[3])) * 1.01 + 1e-6;
        const double ew = fabs((double)K[28]) * E[3] * 1.01 + 1e-6;
        const int ub = fabs((double)xm - g0) <= ex || fabs((double)h0 - xm) <= ex || fabs((double)ym - g1) <= ey ||
                       fabs((double)h1 - ym) <= ey || fabs((double)wm - g3) <= ew || fabs((double)h3 - wm) <= ew;
        const double e = ex > ey ? ex : ey;
        double e3 = e; FM_MAX(e3, fm.me_a[k]); FM_MAX(e3, fm.me_b[k]);
        const double cb = (fabs((double)fm.ma0[k] - fm.mb0[k]) + fabs((double)fm.ma1[k] - fm.mb1[k]) +
                           fabs((double)xm - fm.mb0[k]) + fabs((double)ym - fm.mb1[k])) * 2.0 * e3 * 1.01 + 4.0 * e3 * e3 + 1e-30;
        const int uc = fabs((double)czm) <= cb + FMIN_N;
        if (ub) st->unc_band++;
        if (uc) st->unc_cull++;
        /* two bit-identical input positions: the cross is +-0 in both (same operands, same products) */
        const int eq = (px == fm.pa[0] && py == fm.pa[1] && pz == fm.pa[2]) || (px == fm.pb[0] && py == fm.pb[1] && pz == fm.pb[2]) ||
                       (fm.pa[0] == fm.pb[0] && fm.pa[1] == fm.pb[1] && fm.pa[2] == fm.pb[2]);
        if (uc && eq) st->unc_cull0++;
        if (ub || uc) fm.unc[k] = 1;
        if (ub || (uc && !eq)) fm.unc0[k] = 1;
        if (be != bm) { st->band_flip++; if (!ub) fm_st[k].escaped++; }   /* a flip the gate missed */
        if (be && bm) {
            st->v++;
            if (ade != adm) { st->cull_flip++; if (!uc) fm_st[k].escaped++; }
            FM_MAX(st->dxy, fabs((double)xm - xe)); FM_MAX(st->dxy, fabs((double)ym - ye));
            FM_MAX(st->dz, fabs((double)zm - ze));
            if (se != 0) FM_MAX(st->dst, fabs(((double)sm - se) / se));
            if (te != 0) FM_MAX(st->dst, fabs(((double)tm - te) / te));
            if ((int32_t)(xm * 16.0f) != (int32_t)(xe * 16.0f) || (int32_t)(ym * 16.0f) != (int32_t)(ye * 16.0f)) st->xy16++;
            if (vu_f2u(vu_ftoi(zm, 16.0f)) != vu_f2u(vu_ftoi(ze, 16.0f))) st->z16++;
            if ((int32_t)(fmg * 16.0f) != (int32_t)(fe * 16.0f)) st->fog++;
            if (vu_f2u(sm) != vu_f2u(se) || vu_f2u(tm) != vu_f2u(te)) st->st++;
        }
        fm.mb0[k] = fm.ma0[k]; fm.mb1[k] = fm.ma1[k]; fm.ma0[k] = xm; fm.ma1[k] = ym;
        fm.me_b[k] = fm.me_a[k]; fm.me_a[k] = (float)e;
    }
    fm.eb0 = fm.ea0; fm.eb1 = fm.ea1; fm.ea0 = xe; fm.ea1 = ye; fm.cs = cs;
    memcpy(fm.pb, fm.pa, 12); fm.pa[0] = px; fm.pa[1] = py; fm.pa[2] = pz;
    _mm_setcsr(rm);
}
/* r: pass2_c's result (1 = library path: the batch's vertices are recomputed exactly, only flips count) */
static __attribute__((noinline)) void fm_end(int r) {
    for (int k = 0; k < FM_NM; k++) {
        fm_stat_t *a = &fm_st[k], *b = &fm.t[k];
        a->band_flip += b->band_flip; a->unc_band += b->unc_band; a->unc_cull += b->unc_cull; a->unc_cull0 += b->unc_cull0;
        if (r) continue;
        a->batches++; if (fm.unc[k]) { a->bunc++; a->vb += b->v; }
        if (fm.unc0[k]) { a->bunc0++; a->vb0 += b->v; }
        a->v += b->v; a->cull_flip += b->cull_flip; a->xy16 += b->xy16; a->z16 += b->z16; a->fog += b->fog; a->st += b->st;
        a->unsound += b->unsound;
        FM_MAX(a->dxy, b->dxy); FM_MAX(a->dz, b->dz); FM_MAX(a->dst, b->dst); FM_MAX(a->ratio, b->ratio);
    }
}
void dc_vu1n_ftrv_report(void) {
    for (int k = 0; k < FM_NM; k++) {
        const fm_stat_t *a = &fm_st[k];
        printf("FTRV %-9s: %ld fast-path vertices in %ld batches | max |dxy| %.6f px (%.4f of 1/16), |dZ| %.3f, ST rel %.2e, "
               "|d| %.2f ulp of sum | differ: XY16 %ld, Z %ld, fog %ld, ST %ld | flips band %ld cull %ld | gate: uncertain "
               "band %ld cull %ld (equal inputs %ld) vertices, %ld batches (%ld vertices) exact; equal inputs exempt: %ld batches (%ld vertices) "
               "| bound violations %ld, flips missed %ld\n",
               fm_name[k], a->v, a->batches, a->dxy, a->dxy * 16.0, a->dz, a->dst, a->ratio, a->xy16, a->z16, a->fog, a->st,
               a->band_flip, a->cull_flip, a->unc_band, a->unc_cull, a->unc_cull0, a->bunc, a->vb, a->bunc0, a->vb0, a->unsound, a->escaped);
    }
}
