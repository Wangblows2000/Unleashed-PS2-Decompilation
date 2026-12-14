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
#include <dc/scif.h>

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

typedef struct { uint32_t pc, n, nk; } pc_ent;   /* nk: samples of the [kernel] thread (tid 1 = the EE main thread) */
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

/* Idle attribution (PROF I lines; tools/prof/idlewhy.py). At every sample taken in the KOS idle thread, each blocked
 * kthread that can hold up the game -- the EE main thread ([kernel], tid 1), the other EE threads ("ps2") and the IOP
 * threads ("iop*") -- is counted under the key (tid, genwait message, EE state from dc_ps2k_prof_ee, the first IDLE_RA
 * return addresses on its stack above the saved r15). A stack word counts as a return address when it lies in resident
 * .text and the instruction 4 bytes before it is a call (jsr / bsr / bsrf), or when it lies in the demand-paged .cold
 * range (not read: may be unmapped). Costs only idle time: the scan runs when nothing else could. */
#define IDLE_BITS 9
#define NIDLE (1u << IDLE_BITS)   /* 512 keys x 56 B = 28 KiB, malloc'd at start (optional) */
#define IDLE_RA 10
#define IDLE_SCAN 3072u
#define RAM_HI 0x8D000000u   /* stock 16 MiB */
typedef struct { uint32_t n, tid, ee; const char *msg; uint32_t ra[IDLE_RA]; } idle_ent;
static idle_ent *idl;
static kthread_t *idle_thd;
static volatile uint32_t n_idle, n_idle_dropped;
extern char prof_text_lo[] __asm__("_start"), prof_text_hi[] __asm__("_etext");
extern int dc_cold_contains(uint32_t addr) __attribute__((weak));
extern uint32_t dc_ps2k_prof_ee(const kthread_t *k) __attribute__((weak));
static inline int is_ra(uint32_t w) {
    uint32_t lo = (uint32_t)(uintptr_t)prof_text_lo, hi = (uint32_t)(uintptr_t)prof_text_hi;
    if (w & 1) return 0;
    if (w >= lo + 4 && w < hi) {
        uint16_t h = *(const volatile uint16_t *)(uintptr_t)(w - 4);
        return (h & 0xF0FFu) == 0x400Bu || (h & 0xF000u) == 0xB000u || (h & 0xF0FFu) == 0x0003u;
    }
    return &dc_cold_contains && dc_cold_contains(w);
}
static int idle_cb(kthread_t *t, void *u) {
    (void)u;
    const char *l = t->label;
    if (t->state != STATE_WAIT || !(t->tid == 1 || (l[0] == 'p' && l[1] == 's' && l[2] == '2') ||
                                    (l[0] == 'i' && l[1] == 'o' && l[2] == 'p'))) return 0;
    idle_ent e; memset(&e, 0, sizeof e);
    e.n = 1; e.tid = (uint32_t)t->tid; e.msg = t->wait_msg; e.ee = &dc_ps2k_prof_ee ? dc_ps2k_prof_ee(t) : 0;
    uint32_t sp = t->context.r[15], top = t->stack ? (uint32_t)(uintptr_t)t->stack + (uint32_t)t->stack_size : RAM_HI;
    if (top > sp + IDLE_SCAN) top = sp + IDLE_SCAN;
    if (top > RAM_HI) top = RAM_HI;
    if (sp >= 0x8C000000u && !(sp & 3))
        for (uint32_t a = sp, k = 0; a < top && k < IDLE_RA; a += 4) {
            uint32_t w = *(const volatile uint32_t *)(uintptr_t)a;
            if (is_ra(w)) e.ra[k++] = w;
        }
    uint32_t x0 = e.tid ^ e.ee * 31u, k;
    for (k = 0; k < IDLE_RA; k++) x0 = x0 * 0x01000193u ^ e.ra[k];
    uint32_t h = hash(x0, IDLE_BITS);
    for (k = 0; k < PROBES; k++, h = (h + 1) & (NIDLE - 1)) {
        idle_ent *x = &idl[h];
        if (!x->n) { *x = e; break; }
        if (x->tid == e.tid && x->ee == e.ee && x->msg == e.msg && !memcmp(x->ra, e.ra, sizeof e.ra)) { x->n++; break; }
    }
    if (k == PROBES) n_idle_dropped++;
    return 0;
}
static inline void idle_sample(kthread_t *t) {
    if (!idl || !t) return;
    if (!idle_thd) { if (strcmp(t->label, "[idle]")) return; idle_thd = t; }
    if (t != idle_thd) return;
    n_idle++;
    thd_each(idle_cb, NULL);
}

/* Thread stack high water ("stk:" lines, every PROF window and in every fault / watchdog STK report). The ISR walks
 * the KOS thread list every 32 ticks (~32 ms) and paints each thread it has not seen yet with the stack guard's canary
 * from the stack bottom up to 32 bytes below the thread's saved sp. KOS runs interrupt handlers on its own kernel stack
 * and no thread runs meanwhile, so those words are free. A thread is seen within ~32 ms of its creation; what it used
 * below its sp before that is not measured ("painted at depth D" says where the paint stopped). Stacks the stack guard
 * fills at creation (EE threads, dc_thd_create_guarded) are measured from creation and not painted. hw = top of the
 * stack minus the lowest overwritten word; "FULL" = the bottom word was written (overflow or no paint). */
#define STK_PAINT 0xDEADBEEFu   /* = CANARY of src/platform/dc_stackguard.c */
static void put(const char *s);
#define NSTP 48
typedef struct { int tid; kthread_t *t; uint32_t lo, hi, d0; uint8_t guarded, seen; } stk_ent;
static stk_ent stp[NSTP];
static volatile int nstp;
static volatile uint32_t stk_full;
extern int dc_stack_is_registered(uintptr_t lo) __attribute__((weak));
static int stk_cb(kthread_t *t, void *u) {
    (void)u;
    if (!t->stack || !t->stack_size) return 0;
    uint32_t lo = (uint32_t)(uintptr_t)t->stack, hi = lo + (uint32_t)t->stack_size, sp = t->context.r[15];
    int i;
    for (i = 0; i < nstp; i++) if (stp[i].t == t && stp[i].tid == (int)t->tid && stp[i].lo == lo) return 0;
    int g = &dc_stack_is_registered && dc_stack_is_registered(lo);
    if (!g && (sp < lo + 64 || sp > hi || (sp & 3))) return 0;   /* soft-gUSA r15 offset or odd sp: next round */
    for (i = 0; i < nstp; i++) if (stp[i].tid == (int)t->tid || stp[i].lo == lo) break;   /* reused tid / stack */
    if (i == nstp) { if (nstp == NSTP) { stk_full++; return 0; } nstp = i + 1; }
    stp[i].tid = (int)t->tid; stp[i].t = t; stp[i].lo = lo; stp[i].hi = hi; stp[i].guarded = (uint8_t)g; stp[i].d0 = 0;
    if (!g) {
        for (uint32_t *p = (uint32_t *)(uintptr_t)lo; (uint32_t)(uintptr_t)p < sp - 32u; p++) *p = STK_PAINT;
        stp[i].d0 = hi - sp;
    }
    return 0;
}
static int stk_rep_cb(kthread_t *t, void *u) {
    const char *why = u;
    char b[128];
    uint32_t lo = (uint32_t)(uintptr_t)t->stack;
    for (int i = 0; i < nstp; i++) {
        stk_ent *e = &stp[i];
        if (e->t != t || e->tid != (int)t->tid || e->lo != lo) continue;
        e->seen = 1;
        const uint32_t *p = (const uint32_t *)(uintptr_t)lo;
        uint32_t n = (e->hi - lo) / 4, k = 0;
        while (k < n && p[k] == STK_PAINT) k++;
        if (e->guarded) snprintf(b, sizeof b, "stk: %.24s tid %d size %lu hw %lu (from create)%s [%s]\n", t->label, e->tid,
                                 (unsigned long)(e->hi - lo), (unsigned long)(e->hi - lo - k * 4), k ? "" : " FULL", why);
        else snprintf(b, sizeof b, "stk: %.24s tid %d size %lu hw %lu (painted at depth %lu)%s [%s]\n", t->label, e->tid,
                      (unsigned long)(e->hi - lo), (unsigned long)(e->hi - lo - k * 4), (unsigned long)e->d0, k ? "" : " FULL", why);
        put(b);
        return 0;
    }
    return 0;
}
void dc_prof_stk_report(const char *why) {
    if (!nstp) return;
    for (int i = 0; i < nstp; i++) stp[i].seen = 0;
    thd_each(stk_rep_cb, (void *)why);
    irq_mask_t old = irq_disable();                   /* drop exited threads (the ISR adds entries) */
    int w = 0;
    for (int i = 0; i < nstp; i++) if (stp[i].seen) stp[w++] = stp[i];
    nstp = w;
    irq_restore(old);
    if (stk_full) { char b[64]; snprintf(b, sizeof b, "stk: table full, %lu threads unmeasured\n", (unsigned long)stk_full); put(b); }
}

static void prof_isr(irq_t src, irq_context_t *cx, void *data) {
    (void)src; (void)data;
    TMU_TCR1 = TMU_TCR1 & ~TCR_UNF;   /* ack the underflow */
    n_ticks++;
    if (paused) { n_paused++; return; }
    if (!(n_ticks & 31)) thd_each(stk_cb, NULL);
#ifdef DC_PROF_TRACE
    tr_sample();
#endif
    uint32_t pc = cx->pc, pr = cx->pr;
    n_samples++;
    kthread_t *t = thd_current;
    int tid = t ? (int)t->tid : -1;
    const uint32_t kk = tid == 1;
    uint32_t h = hash(pc >> 1, DC_PROF_PC_BITS), k;
    for (k = 0; k < PROBES; k++, h = (h + 1) & (NPC - 1)) {
        if (pcs[h].pc == pc) { pcs[h].n++; pcs[h].nk += kk; break; }
        if (!pcs[h].n) { pcs[h].pc = pc; pcs[h].n = 1; pcs[h].nk = kk; break; }
    }
    if (k == PROBES) n_dropped++;
    h = hash((pc >> 1) ^ (pr * 0x9E37u), DC_PROF_PR_BITS);
    for (k = 0; k < PROBES; k++, h = (h + 1) & (NPR - 1)) {
        if (prs[h].pc == pc && prs[h].pr == pr) { prs[h].n++; break; }
        if (!prs[h].n) { prs[h].pc = pc; prs[h].pr = pr; prs[h].n = 1; break; }
    }
    for (k = 0; k < NTHD; k++) {
        if (thds[k].n && thds[k].tid == tid) { thds[k].n++; break; }
        if (!thds[k].n) { thds[k].tid = tid; thds[k].t = t; thds[k].n = 1; break; }
    }
    idle_sample(t);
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

/* Serial output. Flycast models the SCIF baud rate: at KOS's 115200 a 100 KB window takes ~9 s, so the console runs
 * at the SCIF's maximum rate (SCBRR2 = 0, 1.5625 Mbaud, ~140 KB/s measured in flycast) for the whole run: the profiler
 * starts before main (constructor / inject entry) while the console is still KOS's synchronous "scif" device (every
 * write waits for the line, so the transmitter is idle), and re-runs KOS's scif_init with that rate (TE/RE off, FIFOs
 * reset, as at boot). KOS's dbgio "scif" device init is scif_init_fake: the real scif_init runs once in arch init,
 * so a rate set with scif_set_parameters alone never reaches the hardware (integration14 relied on that: g62 dumps
 * took 7-12 s at 115200 and the DR bench window's dump never finished; integration16). Before i14 each dump switched
 * the rate and back, which waited for the transmitter to go idle with census text queued at 115200 behind it. A
 * start after dc_dbgio_init (console "dc_scif") keeps the console rate. DC_PROF_FASTSER=0 keeps the console baud (needed with a real serial cable unless the host follows).
 * The console ring (src/platform/dc_dbgio.c) never waits and drops a write that does not fit: the dump (prio 1,
 * sampling paused) sleeps while the ring is short of room instead, so a window larger than the ring goes out whole
 * while the game runs, and other printers keep DUMP_SLACK bytes. */
#ifndef DC_PROF_FASTSER
#define DC_PROF_FASTSER 1
#endif
#define DUMP_SLACK 8192
extern int dc_dbgio_room(void) __attribute__((weak));
static void room_wait(size_t n) {   /* n bytes before xlat: at most 2n in the ring */
    if (!dc_dbgio_room || irq_inside_int()) return;
    for (int t = 0; t < 5000 && dc_dbgio_room() < (int)(2 * n + DUMP_SLACK); t++) thd_sleep(1);
}
static char line[192];
static int  llen;
static void flush_line(void) { if (llen) { line[llen++] = '\n'; line[llen] = 0; room_wait((size_t)llen); dbgio_write_str(line); llen = 0; } }
static void put(const char *s) { room_wait(strlen(s)); dbgio_write_str(s); }
static const char hexd[] = "0123456789abcdef";
static void add_hex(uint32_t v) {
    char t[9]; int i = 8; t[8] = 0;
    do { t[--i] = hexd[v & 15]; v >>= 4; } while (v);
    line[llen++] = ' ';
    while (t[i]) line[llen++] = t[i++];
}
/* entries per line: P lines carry (pc n) pairs, R lines (pc pr n) triples */
static void begin(const char *hdr) { if (!llen) { strcpy(line, hdr); llen = (int)strlen(hdr); } }

/* strcmp callers of game code (ld --wrap=func_00681890, PROF builds): which string compares run how often. The game's
 * name lookups (CSD bsearch comparators func_00288FC0/FB0, the std::map finds func_00285930/002859A0/00285DB0, ...)
 * read scattered name strings: this attributes the strcmp share of the ANON hot-page faults to its callers.
 * "PROF SC <calls> <lost> | <pr> <n> ..." per window, PR = return address in the caller (symbolize.py). */
#define NSC 128
static struct { uint32_t pr, n; } scs[NSC];
static volatile uint32_t sc_calls, sc_lost;
extern int __real_func_00681890(const char *a, const char *b);
int __wrap_func_00681890(const char *a, const char *b) {
    uint32_t pr = (uint32_t)(uintptr_t)__builtin_return_address(0), h = (pr >> 1) * 2654435761u >> 25, k;
    sc_calls++;
    for (k = 0; k < 8; k++) {
        uint32_t s = (h + k) & (NSC - 1);
        if (scs[s].pr == pr) { scs[s].n++; break; }
        if (!scs[s].pr) { scs[s].pr = pr; scs[s].n = 1; break; }
    }
    if (k == 8) sc_lost++;
    return __real_func_00681890(a, b);
}
static void sc_report(int reset) {
    char b[64];
    uint8_t done[NSC] = { 0 };
    snprintf(b, sizeof b, "PROF SC %lu %lu |", (unsigned long)sc_calls, (unsigned long)sc_lost);
    begin(b);
    for (int r = 0; r < 16; r++) {                   /* the 16 busiest callers */
        int best = -1;
        for (int s = 0; s < NSC; s++) if (scs[s].n && !done[s] && (best < 0 || scs[s].n > scs[best].n)) best = s;
        if (best < 0) break;
        done[best] = 1;
        begin("PROF SC+");                           /* continuation lines (begin: only on an empty line) */
        add_hex(scs[best].pr); add_hex(scs[best].n);
        if ((r & 7) == 7) flush_line();
    }
    flush_line();
    if (reset) { memset(scs, 0, sizeof scs); sc_calls = sc_lost = 0; }
}

void dc_prof_dump(const char *tag, int reset) {
    char b[224];
    if (!thds) return;   /* never started: no tables */
    paused = 1;   /* samples taken while dumping are counted as paused, not attributed */
    uint32_t ticks = n_ticks;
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
    for (unsigned i = 0; i < NPC; i++) if (pcs[i].nk) {   /* the [kernel] thread's share (tools/prof/kthread.py) */
        begin("PROF K"); add_hex(pcs[i].pc); add_hex(pcs[i].nk);
        if (++cnt == 12) { flush_line(); cnt = 0; }
    }
    flush_line(); cnt = 0;
    for (unsigned i = 0; i < NPR; i++) if (prs[i].n) {
        begin("PROF R"); add_hex(prs[i].pc); add_hex(prs[i].pr); add_hex(prs[i].n);
        if (++cnt == 8) { flush_line(); cnt = 0; }
    }
    flush_line();
    if (idl) {   /* idle attribution: PROF IN idle-samples dropped; PROF I n tid ee ra0..ra[IDLE_RA-1] message (hex) */
        snprintf(b, sizeof b, "PROF IN %lu %lu\n", (unsigned long)n_idle, (unsigned long)n_idle_dropped); put(b);
        for (unsigned i = 0; i < NIDLE; i++) if (idl[i].n) {
            idle_ent *x = &idl[i];
            char m[24]; int j = 0;
            const char *s = x->msg;
            if (s && (uint32_t)(uintptr_t)s >= 0x8C000000u && (uint32_t)(uintptr_t)s < RAM_HI)
                for (; j < 23 && s[j]; j++) m[j] = s[j] > ' ' && s[j] < 127 ? s[j] : '_';
            if (!j) m[j++] = '-';
            m[j] = 0;
            int o = snprintf(b, sizeof b, "PROF I %lx %lx %lx", (unsigned long)x->n, (unsigned long)x->tid, (unsigned long)x->ee);
            for (int r = 0; r < IDLE_RA; r++) o += snprintf(b + o, sizeof b - o, " %lx", (unsigned long)x->ra[r]);
            snprintf(b + o, sizeof b - o, " %s\n", m);
            put(b);
        }
    }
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
    dc_prof_stk_report("census");
    sc_report(reset);
    {   /* CSD lookup memo (src/mem/dc_csdmemo.c) */
        extern void dc_csdmemo_report(void) __attribute__((weak));
        if (dc_csdmemo_report) dc_csdmemo_report();
    }
    {   /* game behaviour policy counts (src/platform/dc_gamecut.c) */
        extern void dc_gamecut_report(void) __attribute__((weak));
        if (dc_gamecut_report) dc_gamecut_report();
    }
    {   /* native sprintf share (src/platform/dc_sprintf.c) */
        extern void dc_sprintf_report(void) __attribute__((weak));
        if (dc_sprintf_report) dc_sprintf_report();
    }
    snprintf(b, sizeof b, "PROF E %lu\n", (unsigned long)seq);
    put(b);
    if (reset) {
        irq_mask_t old = irq_disable();
        memset(pcs, 0, NPC * sizeof *pcs); memset(prs, 0, NPR * sizeof *prs); memset(thds, 0, NTHD * sizeof *thds);
        if (idl) { memset(idl, 0, NIDLE * sizeof *idl); n_idle = n_idle_dropped = 0; }
        n_samples = n_dropped = n_paused = 0;
        n_ticks = 0;   /* the dump itself is outside every window */
        frame_counts(&last_frames, &last_vbl);   /* frames and vblanks during the dump too (it may sleep, above) */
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
    if (!idl && (idl = malloc(NIDLE * sizeof *idl))) memset(idl, 0, NIDLE * sizeof *idl);   /* optional */
    memset(pcs, 0, NPC * sizeof *pcs); memset(prs, 0, NPR * sizeof *prs); memset(thds, 0, NTHD * sizeof *thds);
    n_samples = n_dropped = n_paused = n_ticks = 0; n_idle = n_idle_dropped = 0; seq = 0; paused = 0;
    running = 1;
#if DC_PROF_FASTSER
    {   const char *con = dbgio_dev_get();
        if (con && !strcmp(con, "scif")) {   /* KOS's synchronous device: nothing in flight */
            scif_set_parameters(1562500, DEFAULT_SERIAL_FIFO);   /* SCBRR2 = 50 MHz / (32 * 1562500) - 1 = 0 */
            scif_init();
        }
    }
#endif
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
