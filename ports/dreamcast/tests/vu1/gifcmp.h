/* Compare two GIF streams of the same VU1 work (reference / translation vs native kernel).  TEST ONLY.
 * Structure must be identical: every GIF tag word, every non-PACKED or A+D word, the register list.  PACKED vertex
 * registers are compared by field: ST/Q relative error (and the unused 4th word exactly), RGBAQ |d| per byte lane,
 * XYZF2 |dx| |dy| in GS units (1/16 pixel), |dz| (Z * 16 as the VU writes it), |dF|, ADC exactly.  Any other differing bit counts as structural. */
#ifndef GIFCMP_H
#define GIFCMP_H
#include <stdint.h>
#include <string.h>
#include <math.h>

typedef struct {
    long qw, verts, words_diff, structural, adc;          /* adc: vertices whose ADC bit differs */
    long rgba_diff, xy_diff, z_diff, f_diff, st_diff;     /* vertices with any difference in that register */
    uint32_t xy_max, z_max, f_max, rgba_max;              /* max |d|: XY in 1/16 px, Z in 1/16 Z units, F, colour lane */
    float st_rel;                                         /* max relative ST/Q error */
    long first_bad_qw;                                    /* first structural difference (-1 none) */
} gifcmp_t;

static inline uint32_t gifcmp_ad(uint32_t a, uint32_t b) { return a > b ? a - b : b - a; }
static inline float gifcmp_f(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }

/* a, b: qwc quadwords each (several packets back to back) */
static inline void gifcmp(const uint32_t *a, const uint32_t *b, uint32_t qwc, gifcmp_t *r) {
    uint32_t q = 0;
#define GC_STRUCT() do { r->structural++; if (r->first_bad_qw < 0) r->first_bad_qw = (long)q; } while (0)
    while (q < qwc) {
        const uint32_t *ta = a + 4 * q, *tb = b + 4 * q;
        r->qw++;
        if (memcmp(ta, tb, 16)) { GC_STRUCT(); return; }  /* tags differ: the rest cannot be aligned */
        uint32_t nloop = ta[0] & 0x7FFF, flg = (ta[1] >> 26) & 3, nreg = (ta[1] >> 28) & 15;
        uint64_t regs = ta[2] | ((uint64_t)ta[3] << 32);
        if (!nreg) nreg = 16;
        q++;
        uint32_t d = flg == 0 ? nloop * nreg : flg == 1 ? (nloop * nreg + 1) / 2 : nloop;
        if (flg != 0) {
            for (uint32_t k = 0; k < d && q < qwc; k++, q++) { r->qw++; if (memcmp(a + 4 * q, b + 4 * q, 16)) { r->words_diff++; GC_STRUCT(); } }
            continue;
        }
        for (uint32_t l = 0; l < nloop; l++) for (uint32_t g = 0; g < nreg && q < qwc; g++, q++) {
            const uint32_t *x = a + 4 * q, *y = b + 4 * q;
            uint32_t id = (regs >> (4 * g)) & 15;
            r->qw++;
            if (!memcmp(x, y, 16)) { if (id == 4 || id == 5) r->verts++; continue; }
            for (int c = 0; c < 4; c++) r->words_diff += x[c] != y[c];
            if (id == 2) {                                 /* ST: S T Q floats, word 3 unused by the GS */
                if (x[3] != y[3]) GC_STRUCT();
                r->st_diff++;
                for (int c = 0; c < 3; c++) {
                    float fa = gifcmp_f(x[c]), fb = gifcmp_f(y[c]), m = fmaxf(fabsf(fa), fabsf(fb));
                    float e = m > 0 ? fabsf(fa - fb) / m : 0;
                    if (!(e <= 1.0f)) e = 1.0f;
                    if (e > r->st_rel) r->st_rel = e;
                }
            } else if (id == 1) {                          /* RGBAQ packed: R G B A in bits 0-7 of each word */
                r->rgba_diff++;
                for (int c = 0; c < 4; c++) {
                    if ((x[c] ^ y[c]) & ~0xFFu) GC_STRUCT();
                    uint32_t dd = gifcmp_ad(x[c] & 0xFF, y[c] & 0xFF); if (dd > r->rgba_max) r->rgba_max = dd;
                }
            } else if (id == 4 || id == 5) {               /* XYZF2 / XYZ2 */
                r->verts++;
                if (((x[0] ^ y[0]) | (x[1] ^ y[1])) & ~0xFFFFu) GC_STRUCT();
                uint32_t dx = gifcmp_ad(x[0] & 0xFFFF, y[0] & 0xFFFF), dy = gifcmp_ad(x[1] & 0xFFFF, y[1] & 0xFFFF);
                if (dx || dy) { r->xy_diff++; if (dx > r->xy_max) r->xy_max = dx; if (dy > r->xy_max) r->xy_max = dy; }
                uint32_t dz = gifcmp_ad(x[2], y[2]);       /* whole word: XYZF2 Z = bits 4-27, the VU writes Z * 16 */
                if (dz) { r->z_diff++; if (dz > r->z_max) r->z_max = dz; }
                if (id == 4) {
                    uint32_t fa = (x[3] >> 4) & 0xFF, fb = (y[3] >> 4) & 0xFF, df = gifcmp_ad(fa, fb);
                    if (df) { r->f_diff++; if (df > r->f_max) r->f_max = df; }
                    if (((x[3] ^ y[3]) >> 15) & 1) r->adc++;
                    if ((x[3] ^ y[3]) & ~0x8FFFu) GC_STRUCT();   /* F = bits 4-11 (0-3: fog fraction), ADC 15 */
                }
            } else GC_STRUCT();
        }
    }
#undef GC_STRUCT
}
#endif
