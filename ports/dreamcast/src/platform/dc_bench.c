/* dc_bench: BENCH=1 (dev instrument, make dist forces it off): on-console autoplay benchmark. One boot, one photo.
 * Replays tests/input/game/common/boot_to_title.pad natively (table from tools/bench/gen_bench.py), then for act 1 of
 * every area does the stage pokes of tests/stage/stage_pad.py with frame skip off, waits for the stage (MActionSonic
 * state >= 8), 150 game updates of countdown, then 30 s of tests/input/bench/play.pad, and records load time, ms per
 * game update (avg / p90 / worst) and the perf line's wait classes in ms per second. The table is drawn when the sweep
 * ends, and also on top of the HANG report and the FATAL screen (dc_hwwatch.c reads dc_bench_row). Runs in the pad thread, once per vblank;
 * all durations are wall clock. */
#include <kos.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#include <string.h>
#include "dc_disc.h"
#include "dc_hwwatch.h"

typedef struct { uint32_t addr, off; uint8_t deref, op; uint32_t v; } bcond_t;
enum { BS_WAIT, BS_PAD, BS_COND, BS_PRESS };
typedef struct { uint8_t op; uint32_t ms, every, btn; int16_t lx, ly, lt, rt; bcond_t c; } bstep_t;
typedef struct { const char *name; uint8_t id, area; uint16_t no; uint8_t night, type; } bstage_t;
#include "bench_tab.h"
#define NELEM(a) ((int)(sizeof(a) / sizeof(a)[0]))
#define NSTAGE NELEM(bench_stages)

#define MODE_W    0x0087099Cu
#define UPDATES_W 0x00874524u
#define MODEREQ_W 0x0087F874u
#define MS_PTR    0x00872CACu       /* MActionSonic*; +0x1C state */
#define COUNTDOWN_UPD 150
#define RUN_MS    30000u
#define LOAD_MS   300000u
#define HIST      1024              /* 1 ms bins (dc_fskip_flip clamps an update to 1 s) */

extern int dc_fskip_mode;

static uint16_t hist[HIST];
static volatile uint32_t h_n, h_us, h_max;
static volatile int measuring;
static volatile int fs_seen;                        /* dc_fskip_mode the measured updates ran with (99: it changed) */
void dc_bench_upd(uint32_t us) {                    /* game thread (dc_perf_update) */
    if (!measuring) return;
    uint32_t ms = us / 1000;
    hist[ms < HIST ? ms : HIST - 1]++;
    int m = dc_fskip_mode;                          /* dc_fskip_flip picks the next frame's skip from it right after this */
    if (!h_n) fs_seen = m; else if (fs_seen != m) fs_seen = 99;
    h_n++; h_us += us;
    if (us > h_max) h_max = us;
}

/* ---------------- table ---------------- */
static char rows[NSTAGE + 2][56];
static int nrows = 1;                               /* row 0 = header */
static char note[56];
volatile int dc_bench_final;
const char *dc_bench_row(int i) {
    if (!rows[0][0]) return NULL;
    if (i < nrows) return rows[i];
    return i == nrows && note[0] ? note : NULL;
}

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
            if (!ok) printf("BENCH: step %d timed out, going on\n", r->i);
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
static uint32_t p90(void) {
    uint32_t want = h_n - h_n / 10, c = 0;
    for (int i = 0; i < HIST; i++) if ((c += hist[i]) >= want) return (uint32_t)i;
    return HIST;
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
static void add_row(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
static void add_row(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    vsnprintf(rows[nrows], sizeof rows[0], fmt, ap);
    va_end(ap);
    printf("BENCH| %s\n", rows[nrows]);
    nrows++;
}
void dc_bench_tick(void) {
    static int st = ST_BOOT, k;
    static run_t run;
    static uint32_t t_stage, t_state, load_ms, u0, p0[DCP_N], t_start;
    static uint64_t busy0;
    if (st == ST_DONE) return;
    uint32_t now = (uint32_t)timer_ms_gettime64();
    if (!rows[0][0]) {
        t_start = now;
        snprintf(rows[0], sizeof rows[0], "BENCH  load s   avg p90  wst    P    D    A    C skip");
        printf("BENCH| %s\n", rows[0]);
    }
    const bstage_t *s = &bench_stages[k];
    switch (st) {
    case ST_BOOT:
        if (!run_steps(&run, bench_boot, NELEM(bench_boot), now)) return;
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
        if ((rd(MODEREQ_W) == 0 && ms_state() < 8) || now - t_state > 60000u) { st = ST_LOAD; t_state = now; }
        return;
    case ST_LOAD:
        dc_fskip_mode = 0;
        if (rd(MODE_W) == 4 && ms_state() >= 8) {
            load_ms = now - t_stage; u0 = rd(UPDATES_W); t_state = now;
            snprintf(note, sizeof note, "%-5s running, loaded in %lu s", s->name, (unsigned long)(load_ms / 1000));
            p_ly = -128;
            st = ST_COUNT;
        } else if (now - t_stage > LOAD_MS) {
            add_row("%-5s NOLOAD mode %lu state %d", s->name, (unsigned long)rd(MODE_W), ms_state());
            goto next;
        }
        return;
    case ST_COUNT:
        dc_fskip_mode = 0;
        if (rd(UPDATES_W) - u0 < COUNTDOWN_UPD && now - t_state < 30000u) return;
        memset(hist, 0, sizeof hist); h_n = h_us = h_max = 0;
        for (int i = 0; i < DCP_N; i++) p0[i] = dc_perf_us[i];
        busy0 = dc_disc_stats.busy_us;
        measuring = 1;
        memset(&run, 0, sizeof run);
        t_state = now;
        st = ST_RUN;
        return;
    case ST_RUN: {
        dc_fskip_mode = 0;
        uint32_t el = now - t_state;
        if (el < RUN_MS) {
            if (run_steps(&run, bench_play, NELEM(bench_play), now)) memset(&run, 0, sizeof run);
            return;
        }
        measuring = 0;
        uint32_t P = (dc_perf_us[DCP_PVR] - p0[DCP_PVR]) / el, A = (dc_perf_us[DCP_AICA] - p0[DCP_AICA]) / el,
                 C = (dc_perf_us[DCP_COLD] - p0[DCP_COLD]) / el, D = (uint32_t)(dc_disc_stats.busy_us - busy0) / el,
                 n = h_n, l10 = load_ms / 100;
        if (n) add_row("%-5s %4lu.%lu %5lu %3lu %4lu %4lu %4lu %4lu %4lu %4s", s->name, (unsigned long)(l10 / 10),
                       (unsigned long)(l10 % 10), (unsigned long)(h_us / n / 1000), (unsigned long)p90(),
                       (unsigned long)(h_max / 1000), (unsigned long)P, (unsigned long)D, (unsigned long)A, (unsigned long)C, fs_name());
        else add_row("%-5s %4lu.%lu  no game update %4lu %4lu %4lu %4lu", s->name, (unsigned long)(l10 / 10),
                     (unsigned long)(l10 % 10), (unsigned long)P, (unsigned long)D, (unsigned long)A, (unsigned long)C);
        goto next; }
    }
    return;
next:
    measuring = 0;
    p_btn = 0; p_lx = p_ly = 0;
    memset(&run, 0, sizeof run);
    if (++k < NSTAGE) { st = ST_POKE; return; }
    st = ST_DONE;
    k = 0;
    snprintf(note, sizeof note, "DONE %d stages, %lu s. ms/update; PDAC ms/s", NSTAGE, (unsigned long)((now - t_start) / 1000));
    printf("BENCH| %s\n", note);
    dc_bench_final = 1;                             /* the watcher thread takes the screen */
}
