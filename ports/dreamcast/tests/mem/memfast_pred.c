/* Host test of the dc_memfast.h predicates (docs/SH4ZAM_ADOPTION.md P2): a table of named address classes (hot-site
 * P0 window VAs, PREF page edges, area-3 edges, devices, overlap, wrap), then 20 M random (dst, src, n) drawn near the
 * class edges against an independent byte-range model written with 64-bit arithmetic.
 *   cc -O2 -I src tests/mem/memfast_pred.c -o build-mem/memfast_pred && build-mem/memfast_pred   ("MEMFAST_PRED ... fails 0") */
#include <stdio.h>
#include <stdint.h>
#include "platform/dc_memfast.h"

/* model: class of one address; a range is RAM if it does not wrap and lies in one class segment */
static int seg(uint64_t a) {
    if (a < 0x80000000u) return 1;                                  /* P0: all port mappings are RAM */
    if (a >= 0x8C000000u && a <= 0x8FFFFFFFu) return 2;             /* P1 area 3 */
    if (a >= 0xAC000000u && a <= 0xAFFFFFFFu) return 3;             /* P2 area 3 */
    return 0;
}
static int m_ram(uint64_t lo, uint64_t hi) { return hi <= 0xFFFFFFFFu && lo <= hi && seg(lo) && seg(lo) == seg(hi); }
static int m_cpy(uint64_t d, uint64_t s, uint64_t n) {
    if (n < ((uint32_t)(s - d) & 4 ? 512u : 256u) || n >= 0x01000000u || (s % 4) || (d % 4)) return 0;
    if (!(d + n <= s || s + n <= d)) return 0;
    if (!m_ram(d, d + n - 1)) return 0;
    if (s < 0x80000000u) return m_ram(s, s + n + 31) && seg(s + n + 31) == 1 && (s - 128) / 4096 == s / 4096 && (s + n + 31) / 4096 == (s + n - 1) / 4096;
    return m_ram(s - 128, s + n + 31);
}
static int m_set(uint64_t d, uint64_t n) { return n >= 64 && n < 0x01000000u && !(d % 8) && !(n % 8) && m_ram(d, d + n - 1); }

static unsigned long fails, checks;
static void row(const char *what, int got, int want) {
    checks++;
    if (got != want) { fails++; printf("MEMFAST_PRED FAIL %s: got %d want %d\n", what, got, want); }
}
#define CPY(d, s, n, want) row("cpy " #d " " #s " " #n, dc_memfast_cpy_ok(d, s, n), want), row("model cpy " #d " " #s " " #n, m_cpy(d, s, n), want)
#define SET(d, n, want) row("set " #d " " #n, dc_memfast_set_ok(d, n), want), row("model set " #d " " #n, m_set(d, n), want)

static uint64_t x = 88172645463325252ull;
static uint32_t rnd(void) { x ^= x << 13; x ^= x >> 7; x ^= x << 17; return (uint32_t)x; }
static uint32_t edge(void) {   /* addresses near the class and page edges */
    static const uint32_t E[] = { 0x00000000u, 0x008B4F00u, 0x00100000u, 0x01F30000u, 0x40000000u, 0x70000000u, 0x7FFFF000u, 0x80000000u,
                                  0x8C000000u, 0x8C010000u, 0x8CFFF000u, 0x8FFFF000u, 0x90000000u, 0xA0800000u, 0xA4000000u, 0xA5000000u,
                                  0xAC000000u, 0xAFFFF000u, 0xB0000000u, 0xC0000000u, 0xCC000000u, 0xE0000000u, 0xFF000000u, 0xFFFFF000u };
    uint32_t b = E[rnd() % (sizeof E / sizeof *E)];
    switch (rnd() & 3) {
    case 0: return b + (rnd() & 0x1FFF) - 0x1000;
    case 1: return b + (rnd() & 0xFFFFF);
    case 2: return b - (rnd() & 0xFF);
    default: return (b & ~0xFFFu) + 0x1000u * (rnd() & 15) + (rnd() & 0xFFF);
    }
}
static uint32_t rlen(void) {
    switch (rnd() & 3) {
    case 0: return rnd() & 0x3FF;
    case 1: return 120 + (rnd() & 15);
    case 2: return rnd() & 0x1FFFF;
    default: return rnd() >> (rnd() & 31);
    }
}

int main(void) {
    /* hot sites (SH4ZAM_ADOPTION.md S1-S5) */
    CPY(0x8C400000u, 0x8C300040u, 12416u, 1);        /* sifman_7: P1 src 64-aligned, dst 256-aligned */
    CPY(0x8C400000u, 0x008B4F00u, 0x880u, 1);        /* DTX packet: P0 window src (scout bug: was rejected) */
    CPY(0x008B4F00u, 0x8C400000u, 0x880u, 1);
    SET(0x008B4F00u, 0x840u, 1);                     /* DTX reply clear */
    SET(0x8C500008u, 0x800u, 1);                     /* inflate fast table, 8-aligned ctx */
    SET(0x8C500004u, 0x800u, 0);                     /* 4-aligned ctx (before _Alignas) */
    CPY(0x8C600000u, 0x8C680000u, 2048u, 1);         /* zram scratch */
    /* sizes and alignment */
    CPY(0x8C400000u, 0x8C300000u, 128u, 0); CPY(0x8C400000u, 0x8C300000u, 255u, 0); CPY(0x8C400000u, 0x8C300000u, 256u, 1); CPY(0x8C400000u, 0x8C300000u, 0x00FFFFFFu, 0);
    CPY(0x8C400000u, 0x8C300000u, 0x01000000u, 0); CPY(0x8C400000u, 0x8C300000u, 0xFFFFFFFFu, 0);
    CPY(0x8C400000u, 0x8C300002u, 256u, 0); CPY(0x8C400001u, 0x8C300000u, 256u, 0); CPY(0x8C400004u, 0x8C300000u, 508u, 0); CPY(0x8C400004u, 0x8C300000u, 512u, 1);
    CPY(0x8C400003u, 0x8C300003u, 256u, 0);
    SET(0x8C400000u, 63u, 0); SET(0x8C400000u, 64u, 1); SET(0x8C400000u, 72u, 1); SET(0x8C400000u, 68u, 0); SET(0x8C400004u, 64u, 0);
    SET(0x8C400000u, 0x01000000u, 0);
    /* overlap */
    CPY(0x8C400000u, 0x8C400000u, 256u, 0); CPY(0x8C400004u, 0x8C400000u, 256u, 0); CPY(0x8C400000u, 0x8C400004u, 256u, 0);
    CPY(0x8C400100u, 0x8C400000u, 256u, 1); CPY(0x8C400000u, 0x8C400100u, 256u, 1); CPY(0x8C4000FCu, 0x8C400000u, 256u, 0);
    /* P0 PREF guard (page edges) */
    CPY(0x8C400000u, 0x00100040u, 256u, 0); CPY(0x8C400000u, 0x0010007Cu, 256u, 0); CPY(0x8C400000u, 0x00100080u, 256u, 1);
    CPY(0x8C400000u, 0x00100080u, 0xF60u, 1);        /* src ends at 0x100FDF: PREF line 0x100FE0 same page */
    CPY(0x8C400000u, 0x00100080u, 0xF64u, 0);        /* ends at 0x100FE3: one line past = next page */
    CPY(0x8C400000u, 0x00100080u, 0xF80u, 0);        /* ends at the page end */
    CPY(0x8C400000u, 0x00100080u, 0x10000u, 1);      /* spans pages, both edges inside */
    CPY(0x00100000u, 0x8C400000u, 0x1000u, 1);       /* P0 dst: no PREF on dst */
    CPY(0x7FFFFF80u, 0x8C400000u, 256u, 0);          /* dst P0 -> P1 straddle */
    CPY(0x7FFFFF00u, 0x8C400000u, 256u, 1);          /* ends at 0x7FFFFFFF */
    CPY(0x8C400000u, 0x7FFFF080u, 0xF00u, 1);
    CPY(0x8C400000u, 0x7FFFF080u, 0xF7Cu, 0);        /* src PREF line past the end leaves P0 */
    /* area 3 edges (P1/P2) */
    CPY(0x8C400000u, 0x8C000040u, 256u, 0); CPY(0x8C400000u, 0x8C000080u, 256u, 1); CPY(0x8C000000u, 0x8C400000u, 256u, 1);
    CPY(0x8FFFFF00u, 0x8C400000u, 256u, 1); CPY(0x8FFFFF00u, 0x8C400000u, 260u, 0);
    CPY(0x8C400000u, 0x8FFFFE00u, 0x1E0u, 1); CPY(0x8C400000u, 0x8FFFFE00u, 0x1E4u, 0);
    CPY(0xAC400000u, 0xAC300000u, 4096u, 1); CPY(0xAC400000u, 0x8C300000u, 4096u, 1); CPY(0x8C400000u, 0xAC300000u, 4096u, 1);
    CPY(0xAC000000u, 0x8C300000u, 4096u, 1); CPY(0x8C400000u, 0xAC000000u, 4096u, 0);
    /* devices and other segments: newlib */
    static const uint32_t dev[] = { 0xA4000000u, 0xA5000000u, 0x85000000u, 0xA0800000u, 0x80800000u, 0x90000000u, 0xB0000000u,
                                    0xCC100000u, 0xC0000000u, 0xE0000000u, 0xE3FFFFE0u, 0xFF000000u, 0xA05F8000u, 0x88000000u, 0xA8000000u };
    for (unsigned i = 0; i < sizeof dev / sizeof *dev; i++) {
        char w[64];
        snprintf(w, sizeof w, "dev %08x dst", dev[i]); row(w, dc_memfast_cpy_ok(dev[i], 0x8C400000u, 4096u), 0);
        snprintf(w, sizeof w, "dev %08x src", dev[i]); row(w, dc_memfast_cpy_ok(0x8C400000u, dev[i], 4096u), 0);
        snprintf(w, sizeof w, "dev %08x set", dev[i]); row(w, dc_memfast_set_ok(dev[i], 4096u), 0);
        snprintf(w, sizeof w, "dev %08x straddle", dev[i]); row(w, dc_memfast_set_ok(dev[i] - 2048u, 4096u), 0);
    }
    /* wrap */
    CPY(0xFFFFFF00u, 0x8C400000u, 0x200u, 0); CPY(0x8C400000u, 0xFFFFFF00u, 0x200u, 0); SET(0xFFFFFF00u, 0x200u, 0);
    unsigned long tab = checks, tabfail = fails;
    /* random against the model */
    unsigned long fast_c = 0, fast_s = 0;
    for (unsigned long i = 0; i < 20000000ul; i++) {
        uint32_t d = edge(), s = (rnd() & 7) ? edge() : d + rlen() - 0x100u, n = rlen();
        if (rnd() & 1) { d &= ~3u; s &= ~3u; }
        if ((rnd() & 3) == 0) n &= ~7u, d &= ~7u;
        int g = dc_memfast_cpy_ok(d, s, n), w = m_cpy(d, s, n);
        fast_c += g; checks++;
        if (g != w) { fails++; if (fails < 20) printf("MEMFAST_PRED FAIL random cpy d %08x s %08x n %u: got %d model %d\n", d, s, n, g, w); }
        g = dc_memfast_set_ok(d, n); w = m_set(d, n);
        fast_s += g; checks++;
        if (g != w) { fails++; if (fails < 20) printf("MEMFAST_PRED FAIL random set d %08x n %u: got %d model %d\n", d, n, g, w); }
    }
    printf("MEMFAST_PRED table %lu checks %lu fails; random %lu checks (cpy fast %lu, set fast %lu); fails %lu\n",
           tab, tabfail, checks - tab, fast_c, fast_s, fails);
    return fails != 0;
}
