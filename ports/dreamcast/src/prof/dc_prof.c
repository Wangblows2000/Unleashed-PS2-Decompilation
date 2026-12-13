/* SH-4 sampling profiler: see dc_prof.h. Dev-only module (src/prof/, wired by the lead via integration.patch). */
#include "dc_prof.h"
#include <stdio.h>
#include <string.h>
#include <kos/irq.h>
#include <kos/thread.h>
#include <kos/dbgio.h>
#include <stdlib.h>
#include <arch/irq.h>
#include <dc/pvr.h>

/* Sample clock: TMU1. KOS uses TMU0 (thread/primary timer) and TMU2 (ms/us clock) and leaves TMU1 unused (default
 * handler only). The watchdog timer would be the other free source, but flycast does not raise its interval interrupt
 * (measured: zero samples), so it cannot be used for emulator profiling.
 * The module calls only KOS functions that every game ELF links (irq, thread create/sleep, dbgio, snprintf, malloc):
 * TMU1 is programmed directly and time is counted in sample ticks, so tools/prof/inject.py can add it to an existing
 * ELF without a relink. */
#define TMU_TSTR  (*(volatile uint8_t  *)0xFFD80004u)
#define TMU_TCOR1 (*(volatile uint32_t *)0xFFD80014u)
#define TMU_TCNT1 (*(volatile uint32_t *)0xFFD80018u)
#define TMU_TCR1  (*(volatile uint16_t *)0xFFD8001Cu)
#define TCR_UNF   0x0100u
#define TCR_UNIE  0x0020u
#define TMU_PCK   (199499520u / 4u)   /* peripheral clock, as KOS timer.c; TPSC 0 = Pck/4 */
#ifndef DC_PROF_PC_BITS
#define DC_PROF_PC_BITS 12          /* 4096 exact-PC entries (32 KiB): a ~2 s window at 997 Hz has < 2000 distinct PCs; keeps PROF RAM near release */
#endif
#ifndef DC_PROF_PR_BITS
#define DC_PROF_PR_BITS 12          /* 4096 (pc, pr) entries (48 KiB) */
#endif
#define NPC (1u << DC_PROF_PC_BITS)
#define NPR (1u << DC_PROF_PR_BITS)
#define NTHD 32
#define PROBES 24

typedef struct { uint32_t pc, n; } pc_ent;
typedef struct { uint32_t pc, pr, n; } pr_ent;
typedef struct { int tid; uint32_t n; kthread_t *t; } th_ent;
static pc_ent *pcs;   /* malloc'd at start (128 KiB + 192 KiB with the defaults) */
static pr_ent *prs;
static th_ent *thds;   /* malloc'd too: the injected blob (tools/prof/inject.py) must fit the bss alignment gap */
static volatile uint32_t n_samples, n_dropped, n_paused, n_ticks;
static volatile int paused, running;
static unsigned cur_hz, cur_period, cur_frames;
static uint32_t seq;
/* rendered frames (KOS pvr_get_stats frame_count: one per pvr_scene_finish, i.e. per dc_gs_pvr_flip that drew) and
 * vblanks since the last dump: symbolize.py turns window samples into ms per frame */
static uint32_t last_frames, last_vbl;
static void frame_counts(uint32_t *fr, uint32_t *vb) {
    pvr_stats_t st; memset(&st, 0, sizeof st);
    if (pvr_get_stats(&st) < 0) { *fr = last_frames; *vb = last_vbl; return; }
    *fr = (uint32_t)st.frame_count; *vb = (uint32_t)st.vbl_count;
}

static inline uint32_t hash(uint32_t x, unsigned bits) { return (x * 2654435761u) >> (32 - bits); }

#ifdef DC_PROF_TRACE
/* Translated-entry sampling (TRACE=1 builds): every translated function stores its MIPS address in the 32-entry ring
 * dc_trace[dc_trace_i++ & 31] (mips2c.py). Each tick adds the entries written since the previous tick (at most the
 * 32 still in the ring) to a per-window count table: a function called often is seen in most windows, one called
 * rarely may be missed. The sets of a run's windows = the code a phase keeps executing (tools/prof/tracehot.py:
 * resident-code candidates for the COLD=1 split). Entries torn by the interrupted store are dropped by the reader
 * (not a function start). */
extern volatile uint32_t dc_trace[32] __attribute__((weak));
extern volatile uint32_t dc_trace_i __attribute__((weak));
#ifndef DC_PROF_TR_BITS
#define DC_PROF_TR_BITS 11          /* 2048 distinct functions per window (16 KiB) */
#endif
#define NTR (1u << DC_PROF_TR_BITS)
static pc_ent *trs;
static uint32_t tr_last;
static volatile uint32_t n_tr, n_tr_dropped;
static inline void tr_sample(void) {
    if (!trs || !&dc_trace_i) return;
    uint32_t i = dc_trace_i, j = i - tr_last > 32 ? i - 32 : tr_last;
    for (; j != i; j++) {
        uint32_t a = dc_trace[j & 31], h = hash(a >> 2, DC_PROF_TR_BITS), k;
        n_tr++;
        for (k = 0; k < PROBES; k++, h = (h + 1) & (NTR - 1)) {
            if (trs[h].pc == a) { trs[h].n++; break; }
            if (!trs[h].n) { trs[h].pc = a; trs[h].n = 1; break; }
        }
        if (k == PROBES) n_tr_dropped++;
    }
    tr_last = i;
}
#endif

static void prof_isr(irq_t src, irq_context_t *cx, void *data) {
    (void)src; (void)data;
    TMU_TCR1 = TMU_TCR1 & ~TCR_UNF;   /* ack the underflow */
    n_ticks++;
    if (paused) { n_paused++; return; }
#ifdef DC_PROF_TRACE
    tr_sample();
#endif
    uint32_t pc = cx->pc, pr = cx->pr;
    n_samples++;
    uint32_t h = hash(pc >> 1, DC_PROF_PC_BITS), k;
    for (k = 0; k < PROBES; k++, h = (h + 1) & (NPC - 1)) {
        if (pcs[h].pc == pc) { pcs[h].n++; break; }
        if (!pcs[h].n) { pcs[h].pc = pc; pcs[h].n = 1; break; }
    }
    if (k == PROBES) n_dropped++;
    h = hash((pc >> 1) ^ (pr * 0x9E37u), DC_PROF_PR_BITS);
    for (k = 0; k < PROBES; k++, h = (h + 1) & (NPR - 1)) {
        if (prs[h].pc == pc && prs[h].pr == pr) { prs[h].n++; break; }
        if (!prs[h].n) { prs[h].pc = pc; prs[h].pr = pr; prs[h].n = 1; break; }
    }
    kthread_t *t = thd_current;
    int tid = t ? (int)t->tid : -1;
    for (k = 0; k < NTHD; k++) {
        if (thds[k].n && thds[k].tid == tid) { thds[k].n++; break; }
        if (!thds[k].n) { thds[k].tid = tid; thds[k].t = t; thds[k].n = 1; break; }
    }
}

static void tmu_start(unsigned hz) {
    irq_mask_t old = irq_disable();
    TMU_TSTR = TMU_TSTR & ~2u;                        /* stop TMU1 (TSTR is shared with TMU0/TMU2) */
    irq_set_handler(EXC_TMU1_TUNI1, prof_isr, NULL);
    TMU_TCOR1 = TMU_TCNT1 = TMU_PCK / (4u * hz);       /* reload: underflow hz times per second */
    TMU_TCR1 = TCR_UNIE;                              /* TPSC 0 (Pck/4), underflow interrupt on, UNF clear */
    irq_set_priority(IRQ_SRC_TMU1, 15);
    TMU_TSTR = TMU_TSTR | 2u;
    irq_restore(old);
}

static void tmu_stop(void) {
    irq_mask_t old = irq_disable();
    TMU_TSTR = TMU_TSTR & ~2u;
    TMU_TCR1 = 0;
    irq_set_priority(IRQ_SRC_TMU1, 0);
    irq_set_handler(EXC_TMU1_TUNI1, NULL, NULL);
    irq_restore(old);
}

/* Serial output. Flycast models the SCIF baud rate: at KOS's 115200 a 100 KB window takes ~9 s, so the dump runs the
 * SCIF at its maximum rate (SCBRR2 = 0, 1.5625 Mbaud, ~140 KB/s measured in flycast) and restores it afterwards.
 * DC_PROF_FASTSER=0 keeps the console baud (needed with a real serial cable unless the host follows the change). */
#ifndef DC_PROF_FASTSER
#define DC_PROF_FASTSER 1
#endif
#define SCBRR2 (*(volatile uint8_t *)0xFFE80004u)
#define SCSCR2 (*(volatile uint16_t *)0xFFE80008u)
#define SCFSR2 (*(volatile uint16_t *)0xFFE80010u)
#define SCFDR2 (*(volatile uint16_t *)0xFFE8001Cu)
/* Rate change only with the transmitter idle and disabled, as KOS scif_init does (SH7750 manual: SCBRR2 is written
 * with TE = RE = 0). Writing SCBRR2 while another thread's byte was in flight wedged flycast's SCIF for good -- no
 * serial output at all afterwards, the game itself kept running (b17 attract run, 2026-12-08, the dump preempted a
 * GS-PVR report mid-line). Bounded waits: TX FIFO empty, then TEND (last stop bit sent). */
static void scif_rate(uint8_t brr) {
    /* the idle check and the switch are one interrupt-masked step: between a plain drain loop and the BRR write,
     * a higher-priority printer (GS-PVR report from the interrupt thread) could still queue a byte (b19 title run:
     * wedged at window 23 after a report preempted the dump). Masked time per attempt: a few register reads; the
     * switch itself ~10 us. */
    for (int t = 0; t < 4000000; t++) {
        irq_mask_t old = irq_disable();
        if ((!((SCFDR2 >> 8) & 0x1F) && (SCFSR2 & 0x40)) || t == 3999999) {   /* FIFO empty and TEND (or give up) */
            uint16_t scr = SCSCR2;
            SCSCR2 = scr & ~0x30u;                          /* TE, RE off */
            SCBRR2 = brr;
            for (volatile int d = 0; d < 2000; d++) {}       /* >= 1 bit time at the slower rate (8.7 us at 115200) */
            SCSCR2 = scr;
            irq_restore(old);
            return;
        }
        irq_restore(old);
    }
}
static char line[192];
static int  llen;
static void flush_line(void) { if (llen) { line[llen++] = '\n'; line[llen] = 0; dbgio_write_str(line); llen = 0; } }
static void put(const char *s) { dbgio_write_str(s); }
static const char hexd[] = "0123456789abcdef";
static void add_hex(uint32_t v) {
    char t[9]; int i = 8; t[8] = 0;
    do { t[--i] = hexd[v & 15]; v >>= 4; } while (v);
    line[llen++] = ' ';
    while (t[i]) line[llen++] = t[i++];
}
/* entries per line: P lines carry (pc n) pairs, R lines (pc pr n) triples */
static void begin(const char *hdr) { if (!llen) { strcpy(line, hdr); llen = (int)strlen(hdr); } }

void dc_prof_dump(const char *tag, int reset) {
    char b[128];
    if (!thds) return;   /* never started: no tables */
    paused = 1;   /* samples taken while dumping are counted as paused, not attributed */
    uint32_t ticks = n_ticks;
#if DC_PROF_FASTSER
    uint8_t brr = SCBRR2; scif_rate(0);
#endif
    snprintf(b, sizeof b, "PROF W %lu %lu %lu %lu %u %lu %s\n", (unsigned long)seq, (unsigned long)(ticks / cur_hz * 1000u + ticks % cur_hz * 1000u / cur_hz),
             (unsigned long)n_samples, (unsigned long)n_dropped, cur_hz, (unsigned long)n_paused, tag ? tag : "-");
    put(b);
    { uint32_t fr, vb; frame_counts(&fr, &vb);
      snprintf(b, sizeof b, "PROF F %lu %lu\n", (unsigned long)(fr - last_frames), (unsigned long)(vb - last_vbl)); put(b);
      if (reset) { last_frames = fr; last_vbl = vb; } }
    for (unsigned k = 0; k < NTHD; k++) if (thds[k].n) {
        /* label read from the thread seen by the ISR (if it has exited since, the text may be stale) */
        snprintf(b, sizeof b, "PROF T %d %lu %.40s\n", thds[k].tid, (unsigned long)thds[k].n, thds[k].t ? thds[k].t->label : "?");
        put(b);
    }
    int cnt = 0;
    for (unsigned i = 0; i < NPC; i++) if (pcs[i].n) {
        begin("PROF P"); add_hex(pcs[i].pc); add_hex(pcs[i].n);
        if (++cnt == 12) { flush_line(); cnt = 0; }
    }
    flush_line(); cnt = 0;
    for (unsigned i = 0; i < NPR; i++) if (prs[i].n) {
        begin("PROF R"); add_hex(prs[i].pc); add_hex(prs[i].pr); add_hex(prs[i].n);
        if (++cnt == 8) { flush_line(); cnt = 0; }
    }
    flush_line();
#ifdef DC_PROF_TRACE
    if (trs) {
        snprintf(b, sizeof b, "PROF CN %lu %lu\n", (unsigned long)n_tr, (unsigned long)n_tr_dropped); put(b);
        cnt = 0;
        for (unsigned i = 0; i < NTR; i++) if (trs[i].n) {
            begin("PROF C"); add_hex(trs[i].pc); add_hex(trs[i].n);
            if (++cnt == 12) { flush_line(); cnt = 0; }
        }
        flush_line();
    }
#endif
    snprintf(b, sizeof b, "PROF E %lu\n", (unsigned long)seq);
    put(b);
#if DC_PROF_FASTSER
    dbgio_flush();   /* the dump onto the line at the fast rate: an interrupt-driven console (dc_dbgio.c) queues it */
    scif_rate(brr);
#endif
    if (reset) {
        irq_mask_t old = irq_disable();
        memset(pcs, 0, NPC * sizeof *pcs); memset(prs, 0, NPR * sizeof *prs); memset(thds, 0, NTHD * sizeof *thds);
        n_samples = n_dropped = n_paused = 0;
        n_ticks = 0;   /* the dump itself is outside every window */
#ifdef DC_PROF_TRACE
        if (trs) { memset(trs, 0, NTR * sizeof *trs); n_tr = n_tr_dropped = 0; tr_last = &dc_trace_i ? dc_trace_i : 0; }
#endif
        irq_restore(old);
    }
    seq++;
    paused = 0;
}

static void *dump_thread(void *p) {
    (void)p;
    while (running) {
        if (cur_frames) {   /* frame windows: dump after every cur_frames rendered frames (polled every 20 ms), or
                             * after cur_period ms (if set) when fewer frames came (loads, static screens: a window
                             * that never closes is lost when the run ends) */
            uint32_t fr, vb; frame_counts(&fr, &vb);
            if (fr - last_frames < cur_frames && !(cur_period && n_ticks / cur_hz * 1000u >= cur_period)) { thd_sleep(20); continue; }
        } else thd_sleep(cur_period);
        if (running) dc_prof_dump(cur_frames ? "frames" : "periodic", 1);
    }
    return NULL;
}

/* period_ms: time windows (0: none, dc_prof_dump by hand); frames: windows of that many rendered frames instead */
void dc_prof_start_frames(unsigned hz, unsigned period_ms, unsigned frames) {
    if (running) return;
    cur_hz = hz ? hz : 997; cur_period = period_ms; cur_frames = frames;
    char b[96];
    if (!pcs) pcs = malloc(NPC * sizeof *pcs);
    if (!prs) prs = malloc(NPR * sizeof *prs);
    if (!thds) thds = malloc(NTHD * sizeof *thds);
    if (!pcs || !prs || !thds) { put("PROF start: no memory\n"); return; }
#ifdef DC_PROF_TRACE
    if (!trs && (trs = malloc(NTR * sizeof *trs))) memset(trs, 0, NTR * sizeof *trs);
    if (!trs) put("PROF start: no memory for the trace table\n");
#endif
    memset(pcs, 0, NPC * sizeof *pcs); memset(prs, 0, NPR * sizeof *prs); memset(thds, 0, NTHD * sizeof *thds);
    n_samples = n_dropped = n_paused = n_ticks = 0; seq = 0; paused = 0;
    running = 1;
    snprintf(b, sizeof b, "PROF start %u Hz period %u ms\n", cur_hz, period_ms);
    put(b);
    frame_counts(&last_frames, &last_vbl);
    tmu_start(cur_hz);
    if (period_ms || frames) {
        kthread_attr_t at; memset(&at, 0, sizeof at);
        /* priority 1 (above the game's threads): a dump runs to completion as one block; the game stalls meanwhile,
         * sampling is paused and the next window starts after it */
        at.create_detached = 1; at.stack_size = 8192; at.prio = 1; at.label = "prof-dump";
        thd_create_ex(&at, dump_thread, NULL);
    }
}

void dc_prof_start(unsigned hz, unsigned period_ms) { dc_prof_start_frames(hz, period_ms, 0); }

void dc_prof_init(void) { dc_prof_start(997, 10000); }

void dc_prof_stop(void) {
    if (!running) return;
    tmu_stop();
    running = 0;
}

/* DC_PROF_AUTO: start from a constructor (KOS runs constructors after thread/IRQ/timer init, before main), so linking
 * this object is the whole integration. DC_PROF_HZ / DC_PROF_PERIOD select the rate and the window length. */
#if defined(DC_PROF_AUTO) || defined(DC_PROF_INJECT)
#ifndef DC_PROF_HZ
#define DC_PROF_HZ 997
#endif
#ifndef DC_PROF_PERIOD
#define DC_PROF_PERIOD 10000
#endif
#ifndef DC_PROF_FRAMES
#define DC_PROF_FRAMES 0   /* N > 0: a window every N rendered frames instead of every DC_PROF_PERIOD ms */
#endif
#endif
#ifdef DC_PROF_AUTO
__attribute__((constructor)) static void dc_prof_auto(void) { dc_prof_start_frames(DC_PROF_HZ, DC_PROF_PERIOD, DC_PROF_FRAMES); }
#endif

/* DC_PROF_INJECT (tools/prof/inject.py): entry used in place of main() in an existing ELF. */
#ifdef DC_PROF_INJECT
int main(int argc, char **argv);
int dc_prof_main(int argc, char **argv) { dc_prof_start_frames(DC_PROF_HZ, DC_PROF_PERIOD, DC_PROF_FRAMES); return main(argc, argv); }
#endif
