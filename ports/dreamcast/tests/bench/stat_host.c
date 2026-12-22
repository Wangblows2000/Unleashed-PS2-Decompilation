/* Host test of the BENCH averaging (src/platform/dc_bench_stat.h) with made-up update times:
 *   cc -O1 -Wall -Isrc/platform tests/bench/stat_host.c -o build/bench_stat && build/bench_stat */
#include <stdio.h>
#include "dc_bench_stat.h"

static int fails;
#define EQ(a, b) do { uint32_t x = (a), y = (b); if (x != y) { printf("FAIL line %d: %s = %u, want %u\n", __LINE__, #a, x, y); fails++; } } while (0)

/* a 30 s window opening at t0: flips at t0 + first, then every dur[i % k] ms, up to the window end */
static void play(bstat_t *s, uint64_t t0, uint32_t first, const uint32_t *dur, int k) {
    bs_reset(s);
    uint64_t t = t0 + first * 1000ull, end = t0 + 30000000ull;
    for (int i = 0; t <= end; i++) { bs_flip(s, t); t += dur[i % k] * 1000ull; }
}
int main(void) {
    static bstat_t s;
    const uint64_t t0 = 5000000, end = t0 + 30000000;

    play(&s, t0, 7, (uint32_t[]){ 33 }, 1);               /* fast: every update 33 ms */
    EQ(s.n, (30000 - 7) / 33); EQ(bs_avg_ms(&s), 33); EQ(bs_p90_ms(&s), 33); EQ(bs_worst_ms(&s, t0, end), 33);

    /* 8 x 20 ms + 2 x 120 ms: average 40, 90th percentile 120 */
    play(&s, t0, 1, (uint32_t[]){ 20, 20, 20, 20, 120, 20, 20, 20, 20, 120 }, 10);
    EQ(bs_avg_ms(&s), 40); EQ(bs_p90_ms(&s), 120); EQ(bs_worst_ms(&s, t0, end), 120);

    /* the first flip ends an update that began before the window: its 2500 ms count nowhere */
    play(&s, t0, 2500, (uint32_t[]){ 100 }, 1);
    EQ(s.n, 275); EQ(bs_avg_ms(&s), 100); EQ(bs_worst_ms(&s, t0, end), 100);

    /* slow: 1500 ms per update is not clamped to 1000; flips at 0.4 .. 28.9 s, 1100 ms open at the end */
    play(&s, t0, 400, (uint32_t[]){ 1500 }, 1);
    EQ(s.n, 19); EQ(bs_avg_ms(&s), 1500); EQ(bs_p90_ms(&s), 1500); EQ(bs_worst_ms(&s, t0, end), 1500);

    /* the update still open at the end is the worst, not part of the average */
    bs_reset(&s); bs_flip(&s, t0 + 1000000); bs_flip(&s, t0 + 3000000);
    EQ(bs_avg_ms(&s), 2000); EQ(bs_p90_ms(&s), 2000); EQ(bs_worst_ms(&s, t0, end), 27000);

    /* one flip, or none: no completed update, worst = what has been open */
    bs_reset(&s); bs_flip(&s, t0 + 4000000);
    EQ(s.n, 0); EQ(bs_avg_ms(&s), 0); EQ(bs_p90_ms(&s), 0); EQ(bs_worst_ms(&s, t0, end), 26000);
    bs_reset(&s);
    EQ(s.n, 0); EQ(bs_worst_ms(&s, t0, end), 30000);

    /* beyond the histogram: p90 stays in the last bin, average and worst are exact */
    bs_reset(&s); bs_flip(&s, t0); bs_flip(&s, t0 + 25000000);
    EQ(bs_avg_ms(&s), 25000); EQ(bs_p90_ms(&s), 9990); EQ(bs_worst_ms(&s, t0, end), 25000);

    printf("bench_stat: %s\n", fails ? "FAIL" : "OK");
    return fails != 0;
}
