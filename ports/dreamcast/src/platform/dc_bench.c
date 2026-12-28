/* dc_bench: BENCH=1 (dev instrument, make dist forces it off): on-console autoplay benchmark. One boot, one photo.
 * Replays tests/input/game/common/boot_to_title.pad natively (table from tools/bench/gen_bench.py), then for act 1 of
 * every area does the stage pokes of tests/stage/stage_pad.py with frame skip off, waits for the stage (MActionSonic
 * state >= 8), 150 game updates of countdown (at most 180 s), then 30 s of tests/input/bench/play.pad, and records load
 * time, ms per game update (avg / p90 / worst, dc_bench_stat.h) and the perf line's wait classes in ms per second. The table is drawn when the sweep
 * ends, and also on top of the HANG report and the FATAL screen (dc_hwwatch.c reads dc_bench_row). Runs in the pad thread, once per vblank;
 * all durations are wall clock. */
#include <kos.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#include <string.h>
#include "dc_disc.h"
#include "../dma/dc_dma.h"
#include "dc_hwwatch.h"
#include "dc_bench_stat.h"

typedef struct { uint32_t addr, off; uint8_t deref, op; uint32_t v; } bcond_t;
enum { BS_WAIT, BS_PAD, BS_COND, BS_PRESS };
typedef struct { uint8_t op; uint32_t ms, every, btn; int16_t lx, ly, lt, rt; bcond_t c; } bstep_t;
typedef struct { const char *name; uint8_t id, area; uint16_t no; uint8_t night, type; const bstep_t *route; int nroute; } bstage_t;
#include "bench_tab.h"
#define NELEM(a) ((int)(sizeof(a) / sizeof(a)[0]))
#define NSTAGE NELEM(bench_stages)

#define MODE_W    0x0087099Cu
#define UPDATES_W 0x00874524u
#define MODEREQ_W 0x0087F874u
#define MS_PTR    0x00872CACu       /* MActionSonic*; +0x1C state */
#define COUNTDOWN_UPD 150
#define COUNT_MS  180000u           /* countdown cap (150 updates at 1.2 s each); a row that hits it is marked 'c' */
#define RUN_MS    30000u
#define LOAD_MS   300000u
/* A row with a route (the last one, "MYKr"): bench_route once, steered by place, in place of 30 s of bench_play. It drives over the spot of Apotos
 * day act 1 where the console hung (user 2026-12-25). Mark '?': a wait ran out, the place was not reached. */

extern int dc_fskip_mode;
extern uint32_t dc_disc_bench[3];   /* dc_disc.c */

static bstat_t upd;
static volatile int measuring;
static volatile int fs_seen;                        /* dc_fskip_mode the measured updates ran with (99: it changed) */
void dc_bench_upd(uint32_t us) {                    /* game thread (dc_perf_update), at the end of an update */
    (void)us;                                       /* clamped to 1 s: timed here instead */
    int o = irq_disable();                          /* the pad thread closes the window */
    if (measuring) {
        int m = dc_fskip_mode;                      /* dc_fskip_flip picks the next frame's skip from it right after this */
        if (!upd.first) fs_seen = m; else if (fs_seen != m) fs_seen = 99;
        bs_flip(&upd, dc_perf_clock());
    }
    irq_restore(o);
}
/* ---------------- table ---------------- */
static char rows[NSTAGE + 3][56];
static int nrows = 1;                               /* row 0 = header, row 1 = the FPU line */
static void add_row(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
/* Below the finished table, two stages a line: the P column by cause (dc_hwwatch.h DCW_*), ms per game update */
static char split[(NSTAGE + 1) / 2][52];
static int nsplit;
static char note[56];
/* Holly's error bits (SB_ISTERR: 4 vertices past TA_ISP_LIMIT, 8 object pointers past TA_OL_LIMIT) of each stage, its load too: "holly errors: 8 CHNd EGBd c SEAn".
 * dc_holly_err starts at 0 for every stage, so a HANG report's S in a bench disc is that stage's; the table's end puts the bits since boot back. */
extern uint32_t dc_holly_err, dc_holly_start;       /* dc_kosfast.c; start: bits from before the first scene, "(start: 8)" */
static char holly[2][72];
static int nholly;
static uint32_t holly_all, holly_last;
static void holly_row(const char *name) {
    int o = irq_disable();
    const uint32_t e = dc_holly_err;
    dc_holly_err = 0;
    irq_restore(o);
    holly_all |= e;
    if (!e) return;
    printf("BENCH: holly %s %lx\n", name, (unsigned long)e);
    if (!nholly) snprintf(holly[nholly++], sizeof holly[0], "holly errors:");
    char w[24], *h = holly[nholly - 1];
    if (h[strlen(h) - 1] == '+') return;
    if (e == holly_last) snprintf(w, sizeof w, " %s", name); else snprintf(w, sizeof w, " %lx %s", (unsigned long)e, name);
    if (strlen(h) + strlen(w) > 52) {
        if (nholly == NELEM(holly)) { strcat(h, " +"); return; }
        h = holly[nholly++];
        snprintf(w, sizeof w, " %lx %s", (unsigned long)e, name);
    }
    strcat(h, w);
    holly_last = e;
}
volatile int dc_bench_final;                        /* 1: all stages done, the table stays */
/* Rows on the screen; final: the stages, the "P ms" block, the holly errors, DONE (nrows + 1 + 7 + 2 + 1 = 28 of 28 lines) */
const char *dc_bench_row(int i) {
    if (!rows[0][0] || i < 0) return NULL;
    if (i < nrows) return rows[i];
    i -= nrows;
    if (dc_bench_final) {
        const int ns = nsplit ? 1 + (nsplit + 1) / 2 : 0;
        if (i < ns) return i ? split[i - 1] : "P ms   TA rend flip  upl  P ms   TA rend flip  upl";
        i -= ns;
        if (i < nholly) return holly[i];
        i -= nholly;
    }
    extern char dc_sq_row[];                        /* dc_sqbench.c; a whole table leaves no line for it: BENCH_STAGES */
    return !i && note[0] ? note : i == (note[0] != 0) && dc_sq_row[0] ? dc_sq_row : NULL;
}

/* ---------------- FPU overlap: does another FPU instruction run beside FDIV / FSQRT? ----------------
 * CPU cycles x 10 of a loop round with six independent FMUL, FDIV alone, both, FSQRT alone, both.  SH-4 core architecture manual, table 76:
 * FDIV / FSQRT hold stage F3 only, so `both` = the FDIV alone; a core that locked the FPU for them would show the sum (about + 6).
 * Once, in the first tick (about 0.6 ms); the cache simulator's latency model rests on it (docs/HW_DIAG.md "Bench disc"). */
#define FPU_LOOP(name, div) __attribute__((noinline, aligned(32))) static uint32_t name(void) { \
    uint32_t n = 1000; const int o = irq_disable(); uint64_t t0 = 0; \
    for (int pass = 0; pass < 2; pass++) {          /* the first one fills the cache */ \
        n = 1000; t0 = timer_ns_gettime64(); \
        __asm__ volatile("fldi1 fr0\n\tfldi1 fr1\n\tfldi1 fr2\n\t.balign 32\n1:\t" div "\n\tdt %0\n\tbf 1b" : "+r"(n) : : \
                         "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr8", "t"); \
    } \
    const uint32_t ns = (uint32_t)(timer_ns_gettime64() - t0); irq_restore(o); return (ns + 250) / 500; }   /* 1000 rounds, 5 ns a cycle: cycles x 10 */
#define SIXMUL "fmul fr0,fr3\n\tfmul fr0,fr4\n\tfmul fr0,fr5\n\tfmul fr0,fr6\n\tfmul fr0,fr7\n\tfmul fr0,fr8"
FPU_LOOP(fl_mul, SIXMUL)
FPU_LOOP(fl_div, "fdiv fr0,fr1")
FPU_LOOP(fl_divmul, "fdiv fr0,fr1\n\t" SIXMUL)
FPU_LOOP(fl_sqrt, "fsqrt fr2")
FPU_LOOP(fl_sqrtmul, "fsqrt fr2\n\t" SIXMUL)

/* ---------------- pad ---------------- */
static uint32_t p_btn;
static int p_lx, p_ly, p_lt, p_rt;
int dc_bench_pad(cont_state_t *st) {                /* port 0: the script is the controller */
    memset(st, 0, sizeof *st);
    st->buttons = p_btn; st->joyx = p_lx; st->joyy = p_ly; st->ltrig = p_lt; st->rtrig = p_rt;
    return 1;
}

/* ---------------- step interpreter ---------------- */
static inline uint32_t rd(uint32_t a) { return *(volatile uint32_t *)(uintptr_t)a; }
static int heap_ptr(uint32_t p) { return p >= 0x00100000u && p < 0x02000000u && !(p & 3); }
static int cond(const bcond_t *c) {
    uint32_t a = c->addr;
    if (c->deref) { uint32_t p = rd(a); if (!heap_ptr(p)) return 0; a = p + c->off; }
    uint32_t v = rd(a), w = c->v;
    switch (c->op) {
    case 0: return v == w;
    case 1: return v != w;
    case 2: return v >= w;
    case 3: return v <= w;
    case 4: return (v & w) != 0;
    case 5: return (v & w) == 0;
    default: return v < 32 && ((w >> v) & 1);
    }
}
typedef struct { int i; uint32_t t0; int in; } run_t;
/* 1 = the list is finished */
static int lost;                                    /* waits that ran out */
static int run_steps(run_t *r, const bstep_t *s, int n, uint32_t now) {
    while (r->i < n) {
        const bstep_t *q = &s[r->i];
        if (!r->in) { r->in = 1; r->t0 = now; }
        uint32_t el = now - r->t0;
        if (q->op == BS_PAD) { p_btn = q->btn; p_lx = q->lx; p_ly = q->ly; p_lt = q->lt; p_rt = q->rt; }
        else if (q->op == BS_WAIT) { if (el < q->ms) return 0; }
        else {
            int ok = cond(&q->c);
            if (!ok && el < q->ms) {
                if (q->op == BS_PRESS) p_btn = (el % q->every) < q->every / 2 ? q->btn : 0;
                return 0;
            }
            if (!ok) { lost++; printf("BENCH: step %d timed out, going on\n", r->i); }
            if (q->op == BS_PRESS) p_btn = 0;
        }
        r->i++; r->in = 0;
    }
    return 1;
}

/* ---------------- sweep ---------------- */
static int ms_state(void) {
    uint32_t p = rd(MS_PTR);
    return heap_ptr(p) ? (int)rd(p + 0x1C) : -1;
}
static void poke_stage(const bstage_t *s) {
    const uint32_t w[][2] = { { 0x0087F7B0u, s->id }, { 0x0087F7B4u, s->area }, { 0x0087F7B8u, s->no }, { 0x0087F7BCu, 0 },
        { 0x0087F7C0u, 0 }, { 0x0087F7C4u, s->night }, { 0x0087F7C8u, s->type }, { 0x0087F7D4u, 0 }, { 0x0087452Cu, 4 },
        { MODEREQ_W, 1 } };
    int o = irq_disable();                          /* the game sees all of them at once */
    for (int i = 0; i < NELEM(w); i++) *(volatile uint32_t *)(uintptr_t)w[i][0] = w[i][1];
    irq_restore(o);
}
static const char *fs_name(void) {
    static char b[8];
    if (fs_seen == 0) return "off";
    if (fs_seen < 0) return "auto";
    if (fs_seen == 99) return "mix";
    snprintf(b, sizeof b, "%d", fs_seen);
    return b;
}
enum { ST_BOOT, ST_POKE, ST_CLEAR, ST_LOAD, ST_COUNT, ST_RUN, ST_DONE };
static uint32_t upto(uint32_t v, uint32_t max) { return v < max ? v : max; }
static void add_row(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    vsnprintf(rows[nrows], sizeof rows[0], fmt, ap);
    va_end(ap);
    printf("BENCH| %s\n", rows[nrows]);
    nrows++;
}
/* A test run plays only some rows: the first one and how many (0: to the end), poked by its pad before the title (tests/input/bench/rows.pad); a console plays all */
volatile uint32_t dc_bench_first, dc_bench_count;
void dc_bench_tick(void) {
    static int st = ST_BOOT, k;
    static run_t run;
    static uint32_t t_stage, t_state, load_ms, u0, p0[DCP_N], w0[DCW_N], a0[DCT_N], a_ms[DCT_N], a_n, t_start;
    static uint64_t busy0, win_us;
    static char m_count, m_play;                    /* row marks: countdown cap hit, left normal play in the window */
    if (st == ST_DONE) return;
    uint32_t now = (uint32_t)timer_ms_gettime64();
    if (!rows[0][0]) {
        t_start = now;
        snprintf(rows[0], sizeof rows[0], "%-6s%6s%6s%5s%6s%4s%4s%4s%4s%5s",   /* the columns of the rows below */
                 "BENCH", "load s", "avg", "p90", "wst", "P", "D", "A", "C", "skip");
        printf("BENCH| %s\n", rows[0]);
        const unsigned long c[5] = { fl_mul(), fl_div(), fl_divmul(), fl_sqrt(), fl_sqrtmul() };
        add_row("fpu/10 mul6 %lu div %lu +mul6 %lu sqrt %lu +mul6 %lu", c[0], c[1], c[2], c[3], c[4]);
    }
    const bstage_t *s = &bench_stages[k];
    switch (st) {
    case ST_BOOT:
        if (!run_steps(&run, bench_boot, NELEM(bench_boot), now)) return;
        if (dc_bench_first < NSTAGE) k = (int)dc_bench_first;
        if (dc_holly_start) snprintf(holly[nholly++], sizeof holly[0], "holly errors: (start: %lx)", (unsigned long)dc_holly_start);
        holly_row("boot");
        st = ST_POKE;
        return;
    case ST_POKE:
        dc_fskip_mode = 0;
        p_btn = 0; p_lx = p_ly = p_lt = p_rt = 0;
        snprintf(note, sizeof note, "%-5s loading (stage %d of %d)", s->name, k + 1, NSTAGE);
        printf("BENCH: %s stg%03u id 0x%02x\n", s->name, s->no, s->id);
        poke_stage(s);
        t_stage = t_state = now;
        st = ST_CLEAR;
        return;
    case ST_CLEAR:                                  /* the previous stage (or the title) is torn down */
        dc_fskip_mode = 0;
        if (rd(MODEREQ_W) == 0 && ms_state() < 8) { st = ST_LOAD; t_state = now; }
        else if (now - t_stage > LOAD_MS) {         /* never take the old stage for the new one */
            add_row("%-4s   NOLOAD old stage, state %d", s->name, ms_state());
            goto next;
        }
        return;
    case ST_LOAD:
        dc_fskip_mode = 0;
        if (rd(MODE_W) == 4 && ms_state() >= 8) {
            load_ms = now - t_stage; u0 = rd(UPDATES_W); t_state = now;
            snprintf(note, sizeof note, "%-5s running, loaded in %lu s", s->name, (unsigned long)(load_ms / 1000));
            p_ly = -128;
            st = ST_COUNT;
        } else if (now - t_stage > LOAD_MS) {
            add_row("%-4s   NOLOAD mode %lu state %d", s->name, (unsigned long)rd(MODE_W), ms_state());
            goto next;
        }
        return;
    case ST_COUNT: {
        dc_fskip_mode = 0;
        uint32_t cu = rd(UPDATES_W) - u0, cms = now - t_state;
        if (cu < COUNTDOWN_UPD && cms < COUNT_MS) return;
        m_count = cu < COUNTDOWN_UPD ? 'c' : ' ';
        m_play = ' ';
        printf("BENCH: %s countdown %lu updates in %lu.%lu s%s\n", s->name, (unsigned long)cu, (unsigned long)(cms / 1000),
               (unsigned long)(cms / 100 % 10), m_count == 'c' ? " (cap)" : "");
        for (int i = 0; i < DCP_N; i++) p0[i] = dc_perf_us[i];
        for (int i = 0; i < DCW_N; i++) w0[i] = dc_perf_pw[i];
        for (int i = 0; i < DCT_N; i++) a0[i] = dc_perf_ta_at[i];
        busy0 = dc_disc_stats.busy_us;
        int o = irq_disable();
        bs_reset(&upd);
        fs_seen = 0;
        win_us = dc_perf_clock();
        measuring = 1;
        irq_restore(o);
        memset(&run, 0, sizeof run);
        lost = 0;
        t_state = now;
        st = ST_RUN;
        return; }
    case ST_RUN: {
        dc_fskip_mode = 0;
        uint32_t el = now - t_state;
        /* died, goal, restart: the action mode leaves play (state 8) or the game leaves the mode */
        if (m_play == ' ' && (rd(MODE_W) != 4 || ms_state() != 8)) {
            m_play = '!';
            printf("BENCH: %s left play %lu s into the run: mode %lu state %d\n", s->name, (unsigned long)(el / 1000),
                   (unsigned long)rd(MODE_W), ms_state());
        }
        if (s->route) {
            if (!run_steps(&run, s->route, s->nroute, now) && m_play != '!') return;
            if (lost && m_play == ' ') m_play = '?';
            if (!el) el = 1;
        } else if (el < RUN_MS) {
            if (run_steps(&run, bench_play, NELEM(bench_play), now)) memset(&run, 0, sizeof run);
            return;
        }
        int o = irq_disable();
        measuring = 0;
        uint64_t end_us = dc_perf_clock();
        irq_restore(o);
        uint32_t P = upto((dc_perf_us[DCP_PVR] - p0[DCP_PVR]) / el, 999), A = upto((dc_perf_us[DCP_AICA] - p0[DCP_AICA]) / el, 999),
                 C = upto((dc_perf_us[DCP_COLD] - p0[DCP_COLD]) / el, 999),
                 D = upto((uint32_t)(dc_disc_stats.busy_us - busy0) / el, 999),
                 n = upd.n, l10 = load_ms / 100, wst = upto(bs_worst_ms(&upd, win_us, end_us), 99999);
        printf("BENCH: %s run %lu updates in %lu ms\n", s->name, (unsigned long)n, (unsigned long)((upd.last - upd.first) / 1000));
        if (n) add_row("%-4s%c%c%4lu.%lu%6lu%5lu%6lu%4lu%4lu%4lu%4lu%5s", s->name, m_count, m_play, (unsigned long)(l10 / 10),
                       (unsigned long)(l10 % 10), (unsigned long)upto(bs_avg_ms(&upd), 99999), (unsigned long)bs_p90_ms(&upd),
                       (unsigned long)wst, (unsigned long)P, (unsigned long)D, (unsigned long)A, (unsigned long)C, fs_name());
        else add_row("%-4s%c%c%4lu.%lu  no update  %6lu%4lu%4lu%4lu%4lu", s->name, m_count, m_play, (unsigned long)(l10 / 10),
                     (unsigned long)(l10 % 10), (unsigned long)wst, (unsigned long)P, (unsigned long)D, (unsigned long)A,
                     (unsigned long)C);
        if (n && !s->route) {                       /* (the screen has no line left for a 15th) */
            uint32_t w[DCW_N];                      /* tenths of a ms per update */
            for (int i = 0; i < DCT_N; i++) a_ms[i] += dc_perf_ta_at[i] - a0[i];     /* (us) */
            a_n += n;
            for (int i = 0; i < DCW_N; i++) w[i] = upto((dc_perf_pw[i] - w0[i]) / n / 100, 999);
            char *const b = split[nsplit / 2] + (nsplit & 1 ? 26 : 0);
            snprintf(b, 27, nsplit & 1 ? "%-4s%3lu.%lu%3lu.%lu%3lu.%lu%3lu.%lu" : "%-4s%3lu.%lu%3lu.%lu%3lu.%lu%3lu.%lu  ", s->name, (unsigned long)(w[0] / 10), (unsigned long)(w[0] % 10),
                     (unsigned long)(w[1] / 10), (unsigned long)(w[1] % 10), (unsigned long)(w[2] / 10), (unsigned long)(w[2] % 10), (unsigned long)(w[3] / 10), (unsigned long)(w[3] % 10));
            printf("BENCH| P ms/update TA, render, flip, upload: %s\n", b);
            nsplit++;
        }
        goto next; }
    }
    return;
next:
    measuring = 0;
    holly_row(s->name);
    p_btn = 0; p_lx = p_ly = 0;
    memset(&run, 0, sizeof run);
    if (++k < NSTAGE && (!dc_bench_count || (uint32_t)k < dc_bench_first + dc_bench_count)) { st = ST_POKE; return; }
    if (!nholly) snprintf(holly[nholly++], sizeof holly[0], "holly errors: none");
    if (nholly < NELEM(holly) && a_n) {             /* column TA by place, all stages: hundredths of a ms an update; and what channel 2 and the TA lost */
        uint32_t c[DCT_N];
        for (int i = 0; i < DCT_N; i++) c[i] = upto(a_ms[i] / a_n / 10, 999);
        snprintf(holly[nholly++], sizeof holly[0], "TA: pool %lu.%02lu reg %lu.%02lu open %lu.%02lu e%lu l%lu a%lu", (unsigned long)(c[0] / 100), (unsigned long)(c[0] % 100), (unsigned long)(c[1] / 100), (unsigned long)(c[1] % 100),
                 (unsigned long)(c[2] / 100), (unsigned long)(c[2] % 100), (unsigned long)upto(dc_dma_stats.end_early, 999), (unsigned long)upto(dc_dma_stats.end_lost, 999), (unsigned long)upto(dc_perf_ta_again, 999));
    }
    printf("BENCH| %s\n", holly[0]);
    if (nholly > 1) printf("BENCH| %s\n", holly[1]);
    int o = irq_disable(); dc_holly_err |= holly_all; irq_restore(o);      /* since boot again */
    st = ST_DONE;
    /* gd: longest good read, ms; good read after the drive's longest pause, ms / s of the pause */
    snprintf(note, sizeof note, "DONE %lus c cap ! left ? lost gd %lu, %lu/%lus", (unsigned long)upto((now - t_start) / 1000, 9999),
             (unsigned long)upto(dc_disc_bench[0], 99999), (unsigned long)upto(dc_disc_bench[1], 99999), (unsigned long)upto(dc_disc_bench[2], 999));
    printf("BENCH| %s\n", note);
    dc_bench_final = 1;                             /* the watcher thread takes the screen */
}
