/* dc_bench_stat: timing of the game updates inside one BENCH measure window (dc_bench.c). No KOS, so that
 * tests/bench/stat_host.c runs the same code. Times are wall clock in us; a "flip" is the end of a game update.
 * The update already running when the window opens is not counted (the first flip only starts the clock). Average = the
 * time from the first to the last flip over the updates between them. Worst also takes the update still running when the
 * window closes. Nothing is clamped to 1 s (dc_gfx_update_end's own times are). */
#pragma once
#include <stdint.h>
#include <string.h>

/* p90 histogram: 1 ms bins below 1 s, 10 ms bins from 1 s to 9.99 s (the last bin takes the rest). */
#define BS_HIST 1900
typedef struct { uint64_t first, last, max; uint32_t n; uint16_t hist[BS_HIST]; } bstat_t;

static inline void bs_reset(bstat_t *s) { memset(s, 0, sizeof *s); }
static inline void bs_flip(bstat_t *s, uint64_t now) {
    if (!s->first) { s->first = s->last = now; return; }
    uint64_t us = now - s->last, ms = us / 1000;
    s->last = now;
    if (us > s->max) s->max = us;
    uint64_t b = ms < 1000 ? ms : 1000 + (ms - 1000) / 10;
    b = b < BS_HIST ? b : BS_HIST - 1;
    if (s->hist[b] < 0xFFFF) s->hist[b]++;
    s->n++;
}
static inline uint32_t bs_avg_ms(const bstat_t *s) { return s->n ? (uint32_t)(((s->last - s->first) / s->n + 500) / 1000) : 0; }   /* nearest ms */
/* lower edge of the bin that holds the 90th percentile */
static inline uint32_t bs_p90_ms(const bstat_t *s) {
    uint32_t want = s->n - s->n / 10, c = 0;
    for (int i = 0; i < BS_HIST; i++)
        if ((c += s->hist[i]) >= want) return (uint32_t)(i < 1000 ? i : 1000 + (i - 1000) * 10);
    return 0;
}
/* start / end: the window. Without any flip the running update is at least the whole window. */
static inline uint32_t bs_worst_ms(const bstat_t *s, uint64_t start, uint64_t end) {
    uint64_t open = end - (s->first ? s->last : start);
    return (uint32_t)((open > s->max ? open : s->max) / 1000);
}
