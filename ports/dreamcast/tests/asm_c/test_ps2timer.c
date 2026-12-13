/* Host equivalence test: src/platform/dc_ps2timer.c (no 64-bit division, src/prof/patches/dc_ps2timer.patch applied)
 * vs the original u64 formulas (old_*, the patch's removed lines, inlined here as the oracle).
 * usage (from ports/dreamcast): tools/memguard.sh 300 sh -c 'cc -O2 -Itests/asm_c/kosstub tests/asm_c/test_ps2timer.c -o build-sh4/test_ps2timer && build-sh4/test_ps2timer' */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef struct { int64_t tv_sec; long tv_nsec; } timespec_t;
static timespec_t now;
static timespec_t timer_gettimespec(void) { return now; }
static uint64_t timer_ns_gettime64(void) { return (uint64_t)now.tv_sec * 1000000000ull + (uint64_t)now.tv_nsec; }
/* oracle: the original conversion (u64 division) */
static long old_GetTimerSystemTime(void) {
    uint64_t ns = timer_ns_gettime64();
    return (long)(uint32_t)(ns * (147456000ull / 1000ull) / 1000000ull);   /* ns * 147456 / 1e6 */
}
static void old_TimerBusClock2USec(uint64_t clocks, int *sec, int *usec) {
    uint64_t s = clocks / 147456000ull;
    *sec = (int)s;
    *usec = (int)((clocks - s * 147456000ull) * 1000000ull / 147456000ull);
}
#include "../../src/platform/dc_ps2timer.c"

static uint64_t rs = 0x9E3779B97F4A7C15ull;
static uint64_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }
static long bad;
static void clk(uint64_t c) {
    int s0, u0, s1, u1;
    old_TimerBusClock2USec(c, &s0, &u0); dc_TimerBusClock2USec(c, &s1, &u1);
    if ((s0 != s1 || u0 != u1) && bad++ < 10) printf("Clock2USec %016llx: old %d.%06d new %d.%06d\n", (unsigned long long)c, s0, u0, s1, u1);
}
static void tim(int64_t s, long ns) {
    now.tv_sec = s; now.tv_nsec = ns;
    long a = old_GetTimerSystemTime(), b = dc_GetTimerSystemTime();
    if (a != b && bad++ < 10) printf("SystemTime %lld.%09ld: old %08lx new %08lx\n", (long long)s, ns, a, b);
}
int main(void) {
    long n = 0;
    /* uptime below 34.7 h (the old ns * 147456 overflow point): every edge plus random points */
    static const long NS[] = {0, 1, 6, 7, 15624, 15625, 15626, 999999, 1000000, 499999999, 999984375, 999999999};
    for (int64_t s = 0; s < 125000; s += (s < 100 ? 1 : 997)) for (int i = 0; i < 12; i++) { tim(s, NS[i]); n++; }
    for (long i = 0; i < 20000000; i++) { tim((int64_t)(rnd() % 125000), (long)(rnd() % 1000000000)); n++; }
    /* clocks: game-sized values (differences of 32-bit tick counts), multiples/edges of 147456000, any 64-bit value */
    for (uint64_t k = 0; k < 40000; k++) for (int d = -2; d <= 2; d++) { clk(k * 147456000ull + (uint64_t)(int64_t)d); n++; }
    static const uint64_t E[] = {0, 1, 0xFFFF, 0x10000, 0xFFFFFFFFull, 0x100000000ull, 0xFFFFFFFFFFFFull, 0x1000000000000ull,
                                 0x7FFFFFFFFFFFFFFFull, 0x8000000000000000ull, 0xFFFFFFFFFFFFFFFFull};
    for (int i = 0; i < 11; i++) { clk(E[i]); n++; }
    for (long i = 0; i < 20000000; i++) { uint64_t r = rnd(); clk(i & 1 ? (uint32_t)r : r >> (rnd() % 64)); n++; }
    printf("test_ps2timer: %ld cases, %ld mismatches\n", n, bad);
    return bad != 0;
}
