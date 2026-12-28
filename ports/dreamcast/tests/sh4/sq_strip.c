/* dc_strip_fq / _nq / _hq through dc_sq_run against dc_strip_f / _n / _h (sh tests/sh4/sq_strip.sh): random batches of 8 to 128 entries, their lines before dirty, clean or not in the
 * cache.  What the DMA would read, what the cache shows, and the entries beside must be right, with another thread's bursts at any moment; PLANT: dc_sqrun.h's faults */
#include <kos.h>
static void waited(void);
#define DC_SQ_TOUCHED() waited()
#include "dc_sqrun.h"
#ifndef PLANT
#define PLANT 0
#endif
dc_sqs_t dc_sqs; kthread_t *thd_current;
dc_sqloop_t dc_strip_f, dc_strip_n, dc_strip_h;
void dc_strip_xm(const float *m);
#define NP 132u
static uint32_t pool[8 * NP] __attribute__((aligned(4096))), ref[8 * NP] __attribute__((aligned(32))), rec[5 * NP], theirs[16] __attribute__((aligned(32)));
#define P2(p) ((volatile uint32_t *)(((uintptr_t)(p) & 0x1FFFFFFFu) | 0xA0000000u))
static uint32_t rs = 0x12345678u, calls;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static float fr(float a, float b) { return a + (b - a) * (float)(int32_t)(rnd() >> 8) * 0x1p-24f; }
static void trap4(uint32_t a, uint32_t b) { register uint32_t r4 __asm__("r4") = a, r5 __asm__("r5") = b; __asm__ volatile("trapa #4" : : "r"(r4), "r"(r5)); }
static void trap6(void (*h)(void)) { register void (*r4)(void) __asm__("r4") = h; __asm__ volatile("trapa #6" : : "r"(r4)); }
static void wb(const uint32_t *p, uint32_t n) { for (; n--; p += 8) __asm__ volatile("ocbwb @%0" : : "r"(p) : "memory"); }
static void other(void) {                               /* a thread that copies by the store queues, as sq_lock .. sq_unlock */
    volatile uint32_t *q = (volatile uint32_t *)0xE0000000u + ((uintptr_t)theirs >> 2 & 0x3FFF8u);
    dc_sqs.gen++; calls++;
    for (uint32_t i = 0; i < 16; i++) q[i] = 0x55550000u + i;
    __asm__ volatile("pref @%0\n	pref @%1" : : "r"(q), "r"(q + 8));
    __asm__ volatile("trapa #5"); for (;;) ;
}
static uint32_t armed;                                 /* the pager waits at the second touch: another thread takes the queues and is stopped after three words */
static void waited(void) {
    if (!armed) return;
    volatile uint32_t *q = (volatile uint32_t *)0xE0000000u + ((uintptr_t)theirs >> 2 & 0x3FFF8u);
    armed = 0; dc_sqs.gen++; dc_sqs.m.holder = (kthread_t *)other;
    for (uint32_t i = 0; i < 3; i++) q[i] = 0x55550000u + i;
}
static uint32_t go_on(void) {                           /* the rest of its burst; 1: it arrived wrong */
    volatile uint32_t *q = (volatile uint32_t *)0xE0000000u + ((uintptr_t)theirs >> 2 & 0x3FFF8u); uint32_t b = 0;
    for (uint32_t i = 3; i < 16; i++) q[i] = 0x55550000u + i;
    __asm__ volatile("pref @%0\n	pref @%1" : : "r"(q), "r"(q + 8)); q[0] = q[8] = 0;
    for (uint32_t i = 0; i < 16; i++) b |= P2(theirs)[i] != 0x55550000u + i;
    dc_sqs.m.holder = NULL;
    return b;
}
int main(void) {
    uint32_t bad = 0, side = 0, view = 0, again = 0, all = 0, no = 0, mid = 0;
    __builtin_sh_set_fpscr((__builtin_sh_get_fpscr() & ~3u) | 1u | 1u << 18);
    const uint32_t mb = (uint32_t)(uintptr_t)pool & ~0xFFFFFu;
    dc_sqs.k = 0xE0200000u - mb; trap4(0xE0200000u, mb & 0x1FFFFFFFu); trap4(0xE0300000u, (mb & 0x1FFFFFFFu) + 0x100000u); trap4(0xE0000000u, (uintptr_t)theirs & 0x1FF00000u);
    thd_current = (kthread_t *)main;
    trap6(other);
    for (uint32_t t = 0; t < 3000; t++) {
        const uint32_t w = rnd() % 3; uint32_t ends[44], *c = ends, n = 0; const uint32_t most = 8 + rnd() % 121;
        while (n < most) { uint32_t b = 3 + rnd() % 24; if (n + b > 128) { if (n >= 8) break; b = 8; } *c++ = ((rnd() & rnd() & 0x3FFFFFF & ((1u << b) - 1)) | 1u << b) >> 1; n += b; }
        *c = 0;
        for (uint32_t i = 0; i < 5 * NP; i++) { union { float f; uint32_t u; } v = { fr(-50.0f, 50.0f) }; rec[i] = i % 5 == 0 || i % 5 == 4 ? rnd() : v.u; }
        const float m0[16] = { fr(-2, 2), fr(-2, 2), 1, 0.01f, fr(-2, 2), fr(-2, 2), 1, 0.01f, fr(-2, 2), fr(-2, 2), 1, 0.01f, 320, 240, 5, 3 }; static float m[16] __attribute__((aligned(8)));
        for (uint32_t i = 0; i < 16; i++) m[i] = m0[i];   /* (dc_strip_xm reads pairs, the stack is only word aligned) */
        dc_strip_k_t k = { fr(100, 200), fr(-900, 0), 1.0f / 4096, fr(-1, 1), 1.0f / 4096, fr(-1, 1), rnd() | 0xFFFFFFu, rnd() & 0xFF000000u, w ? 0 : 0xFF000000u, 0x80000000u };
        static dc_sqloop_t *const F[3] = { dc_strip_f, dc_strip_n, dc_strip_h }, *const Q[3] = { dc_strip_fq, dc_strip_nq, dc_strip_hq };
        dc_strip_xm(m); F[w](&k, rec, ref, ends);
        uint32_t *const d = pool + 16 + 8 * (rnd() & 1);
        for (uint32_t i = 0; i < 8 * NP; i++) P2(pool)[i] = 0xAAAA0000u + i;
        for (uint32_t i = 0; i < NP; i++) { __asm__ volatile("ocbi @%0" : : "r"(pool + 8 * i) : "memory"); const uint32_t q = rnd() % 3; if (q) { volatile uint32_t *e = pool + 8 * i; for (uint32_t j = 0; j < 8; j++) e[j] = q == 1 ? 0xAAAA0000u + 8 * i + j : 0xDDDD0000u + 8 * i + j; } }
        wb(pool, 2); wb(d + 8 * n, 1);
        uint32_t g[24]; for (uint32_t i = 0; i < 24; i++) g[i] = i < 16 ? P2(pool)[i] : P2(d + 8 * n)[i - 16];
        if (!(t & 15)) {                                /* somebody is in the middle of a burst: hands off */
            dc_sqs.m.holder = (kthread_t *)other;
            const uint32_t q = P2(d)[0]; no += dc_sq_run(Q[w], &k, rec, d, ends, n, 0) || P2(d)[0] != q;
            dc_sqs.m.holder = t & 16 ? thd_current : NULL;
        }
        if ((t & 15) == 7) {
            trap6(0); armed = 1; for (uint32_t i = 0; i < 16; i++) P2(theirs)[i] = 0;
            const uint32_t o = dc_sq_run(Q[w], &k, rec, d, ends, n, 0); mid += go_on() | o | armed; trap6(other);
        }
        if (!dc_sq_run(Q[w], &k, rec, d, ends, n, PLANT)) { again++; F[w](&k, rec, d, ends); }
        dc_sqs.m.holder = NULL;
        const uint32_t skip = w == 2 ? 0xA0u : 0;
        for (uint32_t i = 0; i < 8 * n; i++) if (d[i] != ref[i] && !(skip >> (i & 7) & 1)) { view++; break; }
        wb(pool, NP);
        for (uint32_t i = 0; i < 8 * n; i++) if (P2(d)[i] != ref[i] && !(skip >> (i & 7) & 1)) { if (!bad++) printf("first: run %u loop %u n %u entry %u word %u: %x not %x\n", t, w, n, i >> 3, i & 7, P2(d)[i], ref[i]); break; }
        for (uint32_t i = 0; i < 24; i++) if (g[i] != (i < 16 ? P2(pool)[i] : P2(d + 8 * n)[i - 16])) { side++; break; }
        all += n;
    }
    trap6(0);
    uint32_t th = 0; for (uint32_t i = 0; i < 16; i++) th += P2(theirs)[i] != 0x55550000u + i;
    const uint32_t f = bad | side | view | no | th | mid;
    printf("SQ_STRIP %s: %u entries; runs wrong in RAM %u, in the cache %u, beside %u, with the queues taken %u, while the pager waits %u; %u other bursts, wrong %u; made again %u\n", f ? "FAIL" : "PASS", all, bad, view, side, no, mid, calls, th, again);
    { register int r4 __asm__("r4") = f != 0; __asm__ volatile("trapa #1" : : "r"(r4)); }
    return 0;
}
