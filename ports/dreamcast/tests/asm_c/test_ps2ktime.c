/* Host equivalence test: src/platform/dc_ps2k_time.h (no 64-bit division) against the u64 formulas it replaced in
 * dc_ps2k_intc.c / dc_ps2kernel.c.
 * usage (from ports/dreamcast): cc -O2 -Wall tests/asm_c/test_ps2ktime.c -o build-sh4/test_ps2ktime && build-sh4/test_ps2ktime */
#include <stdio.h>
#include "../../src/platform/dc_ps2k_time.h"
static uint64_t rs = 0x9E3779B97F4A7C15ull;
static uint64_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }
int main(void) {
    unsigned long long n = 0, bad = 0;
    for (uint32_t t = 0; t < 65536; t++) {                       /* every u16 alarm span */
        n++; bad += (uint64_t)dc_hsync_ticks_ns(t) != (uint64_t)t * 1000000000000ull / 15734264ull;
    }
    for (uint32_t k = 0; k < 4000000; k++) {                     /* ns -> ms: edges and random, both paths */
        uint64_t v = k < 2000000 ? (uint64_t)(k / 5) * 1000000ull + (k % 5) - 2 : k & 1 ? rnd() >> (rnd() % 40) : (uint32_t)rnd();
        n++; bad += dc_ns_ms(v) != v / 1000000ull;
    }
    for (uint32_t k = 0; k < 4; k++) { uint64_t v = 0xFFFFFFFFull + k - 1; n++; bad += dc_ns_ms(v) != v / 1000000ull; }
    for (uint32_t k = 0; k < 20000000; k++) {                    /* COP0 Count: the old form (below its 17.4 h overflow) and exact */
        uint64_t sec = k < 10000000 ? rnd() % 62000 : rnd() % 0x200000000ull;
        uint32_t nsec = k % 3 ? (uint32_t)(rnd() % 12500000u) * 80u : (uint32_t)(rnd() % 1000000000u);
        unsigned __int128 ns = (unsigned __int128)sec * 1000000000u + nsec;
        n++; bad += dc_cop0_count_at(sec, nsec) != (uint32_t)(ns * 294912u / 1000000u);
        if (sec < 62000) { uint64_t n64 = sec * 1000000000ull + nsec; n++; bad += dc_cop0_count_at(sec, nsec) != (uint32_t)(n64 * 294912ull / 1000000ull); }
    }
    for (uint32_t k = 0; k < 20000000; k++) {                    /* SetCPUTimer span */
        uint32_t x = k < 100000 ? k : k < 200000 ? 0xFFFFFFFFu - (k - 100000) : (uint32_t)rnd();
        n++; bad += dc_cop0_ticks_ns(x) != (uint64_t)x * 1000000ull / 294912ull;
    }
    printf("test_ps2ktime: %llu cases, %llu mismatches\n", n, bad);
    return bad != 0;
}
