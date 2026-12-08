/* Movie audio test (src/aica/aica_movie.c): a whole converted movie track (<NAME>.AST, aica_convert.py --only mov)
 * played from a bursty sequential source, polled once per 60 Hz frame like the movie player does.
 * AICA reference clock: a muted PCM8 channel looping at 44,100 Hz (OCT 0, FNS 0 = one sample per AICA output sample),
 * keyed on by the same KYONEX as the movie, unwrapped every frame. At 22,050 Hz (OCT -1, FNS 0) the movie clock must
 * stay at exactly half the reference: d = 2 * clock - ref is the drift of the A/V clock against the AICA clock.
 *  P1: full movie, no pause: d per frame (min/max), end of stream (clock = total, detection latency).
 *  P2: same file again: pause 3 s (clock frozen, skip measured), source stall 4 s (underrun park), check points,
 *      close while playing.  P3: a file that is not AST1 (AICA MISS, state ERROR).
 * Serial "MV-T: ..." lines; tests/aica/analyze_movie.py checks the emulator's audio.wav against them. */
#include <kos.h>
#include <arch/timer.h>
#include <dc/g2bus.h>
#include <dc/spu.h>
#include <dc/sound/sound.h>
#include <stdio.h>
#include <string.h>
#include "aica/aica_ast.h"
#include "aica/aica_movie.h"
#include "aica/aica_sd.h"
#include "dma/dc_dma.h"

extern const uint8_t mv_ast[], mv_ast_end[];

#define REGBASE 0xA0700000u
#define CH(c, r) (REGBASE + (uint32_t)(c) * 0x80u + (r))
#define REF_P   61440u                 /* reference loop: [0, REF_P) PCM8 samples */

typedef struct { const uint8_t *p; uint32_t n, off, budget; int stall; } msrc_t;
static int32_t mread(void *c, void *dst, uint32_t max) {   /* sector-reader stand-in: bursts of 32 KiB per second */
    msrc_t *s = c;
    if (s->off >= s->n) return -1;
    if (s->stall) return 0;
    uint32_t k = s->n - s->off;
    if (k > max) k = max;
    if (k > s->budget) k = s->budget;
    if (!k) return 0;
    memcpy(dst, s->p + s->off, k);
    s->off += k; s->budget -= k;
    return (int32_t)k;
}

static msrc_t ms;
static aica_mv_t *m;
static int refch, nframe;
static uint32_t ref_last;
static uint64_t ref_ticks, t_on;
static uint64_t ref_now(void) {
    uint32_t ca = aica_chan_pos(refch);
    ref_ticks += (ca + REF_P - ref_last) % REF_P;
    ref_last = ca;
    return ref_ticks;
}
static void frame(void) {
    thd_sleep(16);
    ref_now();                                  /* unwrap the reference every frame (period 1.39 s) */
    if (++nframe % 60 == 0) { ms.budget += 32768; if (ms.budget > 65536) ms.budget = 65536; }
    if (m) aica_mv_poll(m);
}
static uint64_t ms_now(void) { return timer_ms_gettime64(); }
#define EV(tag, ...) do { uint64_t r_ = ref_now(); printf("MV-T: %s t=%llu ref=%llu clk=%lu ", tag, ms_now(), r_, (unsigned long)(m ? aica_mv_clock(m) : 0)); \
                          printf(__VA_ARGS__); printf("\n"); } while (0)

static void ref_setup(void) {
    uint32_t a = snd_mem_malloc(REF_P);
    spu_memset(a, 0, REF_P);
    refch = aica_stream_alloc();
    uint32_t r0 = (1u << 7) | (1u << 9) | ((a >> 16) & 0x7F);      /* PCM8, loop */
    g2_write_32(CH(refch, 0x00), r0);
    g2_write_32(CH(refch, 0x04), a & 0xFFFF);
    g2_write_32(CH(refch, 0x08), 0);
    g2_write_32(CH(refch, 0x0C), REF_P);
    g2_write_32(CH(refch, 0x10), 0x1F);
    g2_write_32(CH(refch, 0x14), 0xF << 10 | 0x1F);
    g2_write_32(CH(refch, 0x18), 0);                                /* OCT 0 FNS 0: 44,100 Hz */
    g2_write_32(CH(refch, 0x1C), 0); g2_write_32(CH(refch, 0x20), 0);
    g2_write_32(CH(refch, 0x24), 0);                                /* no direct output */
    g2_write_32(CH(refch, 0x28), 0xFF00u | 0x24);
    g2_write_32(CH(refch, 0x00), r0 | 0x4000u);                     /* KYONB: started by the movie's KYONEX */
}

static void open_movie(const uint8_t *p, uint32_t n) {
    ms.p = p; ms.n = n; ms.off = 0; ms.budget = 65536; ms.stall = 0;
    aica_mv_src src = { &ms, mread };
    m = aica_mv_open(&src);
    for (int k = 0; k < 600 && aica_mv_state(m) == AICA_MV_PREP && !aica_mv_ready(m); k++) frame();
}
static void run_until_clk(uint32_t smp) { while (aica_mv_state(m) == AICA_MV_PLAYING && aica_mv_clock(m) < smp) frame(); }
static void run_frames(int n) { while (n-- > 0) frame(); }

int main(int argc, char **argv) {
    dc_dma_init();
    aica_sd_init();
    thd_sleep(200);
    uint32_t n = (uint32_t)(mv_ast_end - mv_ast);
    /* ---- P1: full movie ---- */
    ref_setup();
    open_movie(mv_ast, n);
    uint32_t total = aica_mv_total(m), rate = aica_mv_rate(m);
    EV("P1 ready", "state %d total %lu rate %lu bytes %lu file %lu", aica_mv_state(m), (unsigned long)total, (unsigned long)rate,
       (unsigned long)aica_mv_stats(m)->bytes, (unsigned long)n);
    uint64_t w0 = timer_us_gettime64();
    aica_mv_start(m);
    t_on = timer_us_gettime64(); ref_ticks = 0; ref_last = 0;
    EV("P1 on", "state %d", aica_mv_state(m));
    int64_t dmin = 1 << 30, dmax = -(1 << 30);
    uint32_t nd = 0;
    while (aica_mv_state(m) == AICA_MV_PLAYING) {
        frame();
        int ie = irq_disable();                     /* both channel positions read back to back */
        uint32_t c = aica_mv_clock(m);
        uint64_t r = ref_now();
        irq_restore(ie);
        if (aica_mv_state(m) == AICA_MV_PLAYING && c < total) {
            int64_t d = 2 * (int64_t)c - (int64_t)r;
            if (d < dmin) dmin = d;
            if (d > dmax) dmax = d;
            nd++;
            if (nframe % 300 == 0) EV("P1", "d %lld dmin %lld dmax %lld sh4_us %llu", (long long)d, (long long)dmin, (long long)dmax,
                                       (unsigned long long)(timer_us_gettime64() - t_on));
        }
    }
    uint64_t r_end = ref_now(), wall = timer_us_gettime64() - w0;
    const aica_mv_stats_t *s = aica_mv_stats(m);
    EV("P1 end", "state %d total %lu end_latency_out %lld drift_min %lld drift_max %lld n %lu sh4_us %llu aica_s_x1e6 %llu",
       aica_mv_state(m), (unsigned long)total, (long long)r_end - 2 * (long long)total, (long long)dmin, (long long)dmax, (unsigned long)nd,
       (unsigned long long)(timer_us_gettime64() - t_on), (unsigned long long)(r_end * 1000000ull / 44100));
    printf("MV-T: P1 cost polls %lu poll_us %llu poll_max_us %lu at %lu clock_us %llu wall_us %llu sh4_pct_x1000 %llu bytes %lu underruns %lu refills %lu dma %lu pitch_sw %lu\n",
           (unsigned long)s->polls, (unsigned long long)s->poll_us, (unsigned long)s->poll_us_max, (unsigned long)s->poll_max_at, (unsigned long long)s->clock_us,
           (unsigned long long)wall, (unsigned long long)((s->poll_us + s->clock_us) * 100000ull / wall), (unsigned long)s->bytes,
           (unsigned long)s->underruns, (unsigned long)aica_ast_stats.refills, (unsigned long)aica_ast_stats.dma, (unsigned long)aica_ast_stats.pitch_sw);
    aica_mv_close(m); m = NULL;
    run_frames(30);
    /* ---- P2: pause, underrun, close while playing ---- */
    open_movie(mv_ast, n);
    aica_mv_start(m);
    EV("P2 on", "state %d", aica_mv_state(m));
    run_until_clk(5 * rate);
    EV("P2 pause", "-");
    aica_mv_pause(m, 1);
    uint32_t c0 = aica_mv_clock(m), cmin = c0, cmax = c0;
    for (int k = 0; k < 180; k++) { frame(); uint32_t c = aica_mv_clock(m); if (c < cmin) cmin = c; if (c > cmax) cmax = c; }
    EV("P2 resume", "paused clock %lu..%lu", (unsigned long)cmin, (unsigned long)cmax);
    aica_mv_pause(m, 0);
    EV("P2 resumed", "pause_skip %lu", (unsigned long)aica_mv_stats(m)->pause_skip);
    run_frames(60);
    EV("P2 check1", "-");
    run_until_clk(12 * rate);
    EV("P2 stall", "-");
    ms.stall = 1;
    for (int k = 0; k < 240; k++) { frame(); if (k % 15 == 0) EV("P2 stalled", "underruns %lu", (unsigned long)aica_mv_stats(m)->underruns); }
    ms.stall = 0;
    EV("P2 unstall", "underruns %lu", (unsigned long)aica_mv_stats(m)->underruns);
    for (int k = 0; k < 120; k++) { frame(); if (k % 15 == 0) EV("P2 refill", "underruns %lu", (unsigned long)aica_mv_stats(m)->underruns); }
    EV("P2 check2", "-");
    run_frames(120);
    EV("P2 check3", "-");
    run_frames(30);
    EV("P2 close", "-");
    aica_mv_close(m); m = NULL;
    run_frames(60);
    int ch = aica_stream_alloc();
    EV("P2 closed", "next free stream channel %d", ch);
    aica_stream_free(ch);
    /* ---- P3: not an AST1 file ---- */
    static const uint8_t junk[4096];
    open_movie(junk, sizeof junk);
    EV("P3", "state %d", aica_mv_state(m));
    aica_mv_close(m); m = NULL;
    printf("UNLEASHED-DC: exit\n");
    return 0;
}
