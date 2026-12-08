#include "vag_adpcm.h"

/* SPU2 ADPCM predictor coefficients (x/64), same as the PS1 SPU */
static const int32_t vf0[5] = { 0, 60, 115, 98, 122 };
static const int32_t vf1[5] = { 0, 0, -52, -55, -60 };

void vag_decode_block(const uint8_t *blk, int16_t *out, vag_dec_t *d) {
    int shift = blk[0] & 15, f = (blk[0] >> 4) & 7;
    if (f > 4) f = 4;
    if (shift > 12) shift = 9;                          /* reserved shift values behave as 9 on the SPU */
    int32_t h1 = d->h1, h2 = d->h2;
    for (int i = 0; i < 28; i++) {
        int nib = (blk[2 + i / 2] >> ((i & 1) * 4)) & 15;
        int32_t s = (int32_t)(int16_t)(nib << 12) >> shift;
        s += (h1 * vf0[f] + h2 * vf1[f] + 32) >> 6;
        if (s > 32767) s = 32767; else if (s < -32768) s = -32768;
        h2 = h1; h1 = s;
        out[i] = (int16_t)s;
    }
    d->h1 = h1; d->h2 = h2;
}

/* AICA ADPCM: step scale per magnitude code and the decoder update (as implemented by the AICA; matches the
 * Yamaha YMZ/AICA decoders in flycast and MAME). */
static const int32_t qs[8] = { 0x0E6, 0x0E6, 0x0E6, 0x0E6, 0x133, 0x199, 0x200, 0x266 };

static inline int32_t clip16(int32_t v) { return v > 32767 ? 32767 : v < -32768 ? -32768 : v; }
static inline int32_t clipq(int32_t q) { return q < 127 ? 127 : q > 24576 ? 24576 : q; }
static inline int32_t magn(int32_t step, int q) { int32_t m = (step * (q * 2 + 1)) >> 3; return m > 0x7FFF ? 0x7FFF : m; }
static inline int32_t dec1(int code, aadpcm_t *e) {
    int32_t mag = magn(e->step, code & 7);
    int32_t v = clip16(code & 8 ? e->pred - mag : e->pred + mag);
    e->step = clipq((e->step * qs[code & 7]) >> 8);
    e->pred = v;
    return v;
}
/* magnitude code whose reconstruction is nearest to d >= 0 (ties -> smaller); binary search, no division */
static inline int nearest(int32_t d, int32_t s) {
    int32_t d2 = d * 2;
    int q = d2 > magn(s, 3) + magn(s, 4) ? 4 : 0;
    if (d2 > magn(s, q + 1) + magn(s, q + 2)) q += 2;
    if (d2 > magn(s, q) + magn(s, q + 1)) q += 1;
    return q;
}

void aadpcm_encode(const int16_t *in, int n, uint8_t *out, aadpcm_t *e) {
    for (int i = 0; i < n; i++) {
        int32_t diff = in[i] - e->pred;
        int code = diff < 0 ? 8 | nearest(-diff, e->step) : nearest(diff, e->step);
        dec1(code, e);                                  /* encoder state = AICA decoder state */
        if (i & 1) out[i >> 1] |= (uint8_t)(code << 4);
        else out[i >> 1] = (uint8_t)code;
    }
}

void aadpcm_decode(const uint8_t *in, int n, int16_t *out, aadpcm_t *d) {
    for (int i = 0; i < n; i++) out[i] = (int16_t)dec1((in[i >> 1] >> ((i & 1) * 4)) & 15, d);
}

/* Beam search encoder (build-time tool): keeps the K lowest squared-error paths, states deduplicated. */
#ifdef AADPCM_BEAM
#include <stdlib.h>
#include <string.h>
typedef struct { int32_t pred, step; double cost; int32_t parent; uint8_t code; } node_t;
static int ncmp(const void *a, const void *b) { double x = ((const node_t *)a)->cost, y = ((const node_t *)b)->cost; return x < y ? -1 : x > y; }
void aadpcm_encode_beam(const int16_t *in, int n, uint8_t *out, aadpcm_t *e, int K) {
    node_t *hist = malloc(sizeof(node_t) * (size_t)K * (size_t)n), *cand = malloc(sizeof(node_t) * (size_t)K * 16);
    node_t cur[64]; int nc = 1;
    if (K > 64) K = 64;
    cur[0] = (node_t){ e->pred, e->step, 0.0, -1, 0 };
    for (int i = 0; i < n; i++) {
        int m = 0;
        for (int a = 0; a < nc; a++) for (int c = 0; c < 16; c++) {
            aadpcm_t t = { cur[a].pred, cur[a].step };
            int32_t v = dec1(c, &t);
            double err = (double)(v - in[i]);
            cand[m++] = (node_t){ t.pred, t.step, cur[a].cost + err * err, a, (uint8_t)c };
        }
        qsort(cand, (size_t)m, sizeof *cand, ncmp);
        int k = 0;
        for (int j = 0; j < m && k < K; j++) {
            int dup = 0;
            for (int q = 0; q < k; q++) if (hist[(size_t)i * K + q].pred == cand[j].pred && hist[(size_t)i * K + q].step == cand[j].step) { dup = 1; break; }
            if (!dup) hist[(size_t)i * K + k++] = cand[j];
        }
        for (int q = 0; q < k; q++) { cur[q] = hist[(size_t)i * K + q]; cur[q].parent = hist[(size_t)i * K + q].parent; }
        nc = k;
    }
    /* backtrack from the best final node */
    int idx = 0;
    for (int i = n - 1; i >= 0; i--) {
        node_t *nd = &hist[(size_t)i * K + idx];
        if (i & 1) out[i >> 1] = (uint8_t)((out[i >> 1] & 0x0F) | nd->code << 4);
        else out[i >> 1] = (uint8_t)((out[i >> 1] & 0xF0) | nd->code);
        idx = nd->parent;
    }
    for (int i = 0; i < n; i++) dec1((out[i >> 1] >> ((i & 1) * 4)) & 15, e);   /* advance e to the end state */
    free(hist); free(cand);
}
#endif
