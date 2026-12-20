/* host: src/mem/dc_nowms.h == the 64-bit form dc_vmem.c used ((uint32_t)(ns / 1000000)), over the KOS timer's range
 * (tv_nsec = ticks * 80 < 1e9): every millisecond edge, 32-bit wrap of the result, random times. */
#include <stdio.h>
#include "mem/dc_nowms.h"
static uint32_t ref(uint64_t sec, uint32_t nsec) { return (uint32_t)((sec * 1000000000ull + nsec) / 1000000u); }
int main(void) {
    uint64_t x = 0x2545F4914F6CDD1Dull, n = 0, bad = 0;
    static const uint64_t secs[] = { 0, 1, 59, 3600, 86399, 4294967, 4294968, 8589934, 0xFFFFFFFFull, 0x100000000ull, 0x123456789ull };
    for (unsigned k = 0; k < sizeof secs / sizeof *secs; k++)
        for (uint32_t ms = 0; ms < 1000; ms++)
            for (int d = -2; d <= 2; d++) {
                int64_t ns = (int64_t)ms * 1000000 + d * 80;
                if (ns < 0 || ns >= 1000000000) continue;
                n++; bad += dc_nowms(secs[k], (uint32_t)ns) != ref(secs[k], (uint32_t)ns);
            }
    for (unsigned k = 0; k < 20000000u; k++) {
        x ^= x << 13; x ^= x >> 7; x ^= x << 17;
        uint64_t sec = (x >> 20) & (k & 1 ? 0xFFFFFull : 0x1FFFFFFFFull);
        uint32_t nsec = (uint32_t)(x % 12500000u) * 80u;
        n++; bad += dc_nowms(sec, nsec) != ref(sec, nsec);
    }
    printf("nowms_host: %llu times, %llu mismatches\n", (unsigned long long)n, (unsigned long long)bad);
    return bad != 0;
}
