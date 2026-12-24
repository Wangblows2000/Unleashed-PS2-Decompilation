/* ta_opb_est (src/pvr/pvr_ta.c) against the one of 4abcc0902 on random lists: result, tiles and drawn vertices equal (tests/pvr/opb_est.sh; host and SH-4) */
#ifdef __sh__
#include <kos.h>
#include <arch/timer.h>
#endif
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define TA_CHUNK 128u
#define TA_NL 3
#define NCH 8u
static uint32_t pool[NCH * 128 * 8] __attribute__((aligned(32)));
static inline uint32_t *ta_entry(int l, uint32_t i) { (void)l; return pool + 8 * i; }
uint16_t ta_opb_pool[3][300]; uint32_t ta_opb_draw[3];
#include "new.inc"
#include "old.inc"
static uint32_t sd = 1; static uint32_t rnd(void) { sd ^= sd << 13; sd ^= sd >> 17; sd ^= sd << 5; return sd; }
static float rf(float a, float b) { return a + (b - a) * (float)(rnd() >> 8) * 0x1p-24f; }
int main(void) {
    static uint16_t P[300]; uint32_t bad = 0, sumt = 0; uint64_t tn = 0, to = 0;
#ifdef __sh__
    const int N = 6000;
#else
    const int N = 400000;
#endif
    for (int c = 0; c < N; c++) {
        const uint32_t kind = rnd() & 7; const float cx = rf(-200, 900), cy = rf(-200, 700), sp = kind < 5 ? rf(4, 200) : 900;
        const uint32_t pe = 1 + rnd() % 24, ph = 1 + rnd() % 24;
        float x = cx, y = cy;
        for (uint32_t i = 0; i < NCH * 128; i++) {
            uint32_t *w = pool + 8 * i;
            w[0] = rnd() % ph == 0 ? rnd() % 0xE0000000u : (rnd() % pe == 0 ? 0xF0000000u : 0xE0000000u);
            x += rf(-sp, sp); y += rf(-sp, sp); if (!(rnd() & 15)) { x = cx; y = cy; }
            ((float *)w)[1] = x; ((float *)w)[2] = y;
            if (kind == 7 && !(rnd() & 31)) { ((float *)w)[1] = rf(-1, 1) * (rnd() & 1 ? 1e9f : 1e6f); ((float *)w)[2] = rf(-1, 1) * (rnd() & 1 ? 1e10f : 1e5f); }
        }
        const uint32_t s = rnd() % 300, e = s + rnd() % (NCH * 128 - 300), run = rnd() & 1 ? 12 : 128;
        memset(ta_opb_pool, 0, sizeof ta_opb_pool); ta_opb_draw[0] = 0;
#ifdef __sh__
        uint64_t t0 = timer_ns_gettime64();
#endif
        const uint32_t a = est_old(0, s, e, run), da = ta_opb_draw[0];
#ifdef __sh__
        to += timer_ns_gettime64() - t0;
#endif
        memcpy(P, ta_opb_pool[0], sizeof P); memset(ta_opb_pool, 0, sizeof ta_opb_pool); ta_opb_draw[0] = 0;
#ifdef __sh__
        t0 = timer_ns_gettime64();
#endif
        const uint32_t b = est_new(0, s, e, run);
#ifdef __sh__
        tn += timer_ns_gettime64() - t0;
#endif
        sumt += a;
        if ((a != b || da != ta_opb_draw[0] || memcmp(P, ta_opb_pool[0], sizeof P)) && bad++ < 4) printf("OPB case %d kind %lu: %lu %lu, drawn %lu %lu\n", c, (unsigned long)kind, (unsigned long)a, (unsigned long)b, (unsigned long)da, (unsigned long)ta_opb_draw[0]);
    }
    printf("OPB %d lists, %lu pointers, %lu differ; ns %lu -> %lu\nOPB DONE\n", N, (unsigned long)sumt, (unsigned long)bad, (unsigned long)(to / N), (unsigned long)(tn / N));
#ifdef __sh__
    for (;;) thd_sleep(100);
#endif
}
