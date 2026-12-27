/* dc_hwwatch: the one hang report for real hardware (no serial cable needed); replaces the old "HANG beat" line and the
 * separate "PVR HANG" render-timeout screen. Diagnostics only: it reads state, it repairs nothing.
 * A thread above every port thread wakes once a second and watches dc_hw_beat (bumped per flip in gs_pvr.c and per
 * shown movie frame in dc_movie.c). In stage play 10 s without a beat, anywhere else (loads, boot,
 * menus) 60 s, paints the report over the displayed picture, again every 10 s while the hang lasts (#n counts them), and
 * prints it on serial. pvr_ta.c paints it too at the 20th PVR render timeout (its "PVR HANG" line on top).
 *   header: tag#n, beat, uptime s, EE scheduler (token holder, pending preemption, dispatch / EIE state, mutex waits);
 *           SH-4 DMAC (DMAOR, ch2 CHCR / TCR) and Holly DMA starts (C2DST ch2, AICA G2 ch0 enable/start, GD
 *           enable/start, maple); ISTNRM / ISTERR / ISTEXT; the port's DMA queues and disc reader; PVR (render
 *           timeouts, the awaited scene, TA bytes per list of the last frame); the last perf line (src/prof/dc_hud.c).
 *   one line per thread: label, priority, KOS state, wait (message, object: a registered name, "gateN" for an EE token
 *           gate, "m>owner" for a KOS mutex, else its address), EE thread state, two call-chain entries; main and the EE
 *           token holder get a whole call-chain line. Threads parked on their EE gate share one line.
 * Call chains: the thread's saved stack (KOS context r15 up to its stack top, at most 4 KiB) scanned for words that
 * are return addresses: inside .text with a jsr / bsr / bsrf 4 bytes before them, or inside the paged code windows
 * (.cold 0x40.., overlays 0x60..; not read: a miss there would page). Frames of the KOS wait primitives are skipped.
 * Entries are raw (no symbol table in RAM): .text as 6 hex digits of 0x8Cxxxxxx, cold "c" + 6, overlay "o" + 6;
 * tools/hang_symbolize.py turns a photographed report into function+offset with the release ELF.
 * Font: the BIOS 12x24 ASCII glyphs reduced to 12x16 (rows OR-merged) and cached at start (3 KiB, shared with the
 * perf line), so a report never takes the BIOS font lock; 28 rows of 52 columns. Drawn into the framebuffer the video
 * output reads (FB_R_SOF1/2, any depth, interlaced or not), so no other VRAM is touched; display off: KOS
 * vid_set_start(0). Costs one thread waking once a second; a hang with IRQs masked cannot be reported.
 * Fatal stops (dc_hw_fatal below) paint their own screen: the watcher cannot run after one. */
#include "platform/dc_crumb.h"
#include "platform/dc_hwwatch.h"
#include "platform/dc_stackguard.h"
#include <kos.h>
#include <kos/thread.h>
#include <kos/mutex.h>
#include <dc/biosfont.h>
#include <dc/video.h>
#include <arch/irq.h>
#include <arch/timer.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#include <string.h>

volatile uint32_t dc_hw_beat;
static kthread_t *main_thd, *watch_thd;

/* ---------------- wait object names ---------------- */
#define NNAME 24
static struct { const void *o; const char *n; } names[NNAME];
void dc_hw_name(const void *obj, const char *name) {
    for (int i = 0; i < NNAME; i++) if (!names[i].o || names[i].o == obj) { names[i].o = obj; names[i].n = name; return; }
}
static const char *name_of(const void *o) {
    for (int i = 0; i < NNAME && names[i].o; i++) if (names[i].o == o) return names[i].n;
    return NULL;
}

/* ---------------- font: BIOS 12x24 -> 12x16, cached ---------------- */
extern int lock_bfont(void);
extern int unlock_bfont(void);
uint16_t dc_hw_gly[95][16];             /* also drawn by the perf line (dc_hud.c) */
#define gly dc_hw_gly
static int gly_ok;
static void gly_load(void) {
    for (int c = 32; c < 127; c++) {
        const uint8_t *ch = bfont_find_char((uint32_t)c);
        uint16_t r[24];
        for (int y = 0; y < 24; y += 2, ch += 3) {
            r[y] = (uint16_t)((ch[0] << 4) | (ch[1] >> 4));
            r[y + 1] = (uint16_t)(((ch[1] & 0xF) << 8) | ch[2]);
        }
        for (int y = 0; y < 16; y++) gly[c - 32][y] = r[(3 * y) / 2] | r[(3 * y + 1) / 2];
    }
    gly_ok = 1;
}
static void gly_init(void) { lock_bfont(); gly_load(); unlock_bfont(); }

/* ---------------- framebuffer the video output reads ---------------- */
#define FB_R_CTRL   (*(volatile uint32_t *)0xA05F8044u)
#define FB_R_SOF1   (*(volatile uint32_t *)0xA05F8050u)
#define FB_R_SOF2   (*(volatile uint32_t *)0xA05F8054u)
#define FB_R_SIZE   (*(volatile uint32_t *)0xA05F805Cu)
#define SPG_CONTROL (*(volatile uint32_t *)0xA05F80D0u)
static struct { uint32_t s1, s2, stride, w, h; int bpp, il; } fb;
static int fb_pick(void) {
    static const int depth[4] = { 2, 2, 3, 4 };
    uint32_t ctrl = FB_R_CTRL, sz = FB_R_SIZE;
    uint32_t wl = (sz & 0x3FFu) + 1, lines = ((sz >> 10) & 0x3FFu) + 1, mod = (sz >> 20) & 0x3FFu;
    fb.bpp = depth[(ctrl >> 2) & 3];
    fb.w = wl * 4 / (uint32_t)fb.bpp;
    fb.stride = (wl + (mod ? mod : 1) - 1) * 4;
    fb.il = (SPG_CONTROL >> 4) & 1;
    fb.h = fb.il ? lines * 2 : lines;
    fb.s1 = FB_R_SOF1 & 0x007FFFFCu; fb.s2 = FB_R_SOF2 & 0x007FFFFCu;
    return (ctrl & 1) && fb.w >= 624 && fb.h >= 464 && fb.stride <= 8192;
}
static inline volatile uint8_t *fb_line(uint32_t y) {
    uint32_t base = fb.il ? ((y & 1) ? fb.s2 : fb.s1) : fb.s1, row = fb.il ? y >> 1 : y;
    return (volatile uint8_t *)(0xA5000000u + ((base + row * fb.stride) & 0x007FFFFFu));
}
static inline void px(volatile uint8_t *p, uint32_t x, uint32_t c) {
    if (fb.bpp == 2) ((volatile uint16_t *)p)[x] = (uint16_t)c;
    else if (fb.bpp == 4) ((volatile uint32_t *)p)[x] = c;
    else { p[3 * x] = (uint8_t)c; p[3 * x + 1] = (uint8_t)c; p[3 * x + 2] = (uint8_t)c; }
}
#define ROWS 28
#define COLS 52
#define Y0   24
#define X0   8
static void fb_clear(void) {
    for (uint32_t y = 0; y < fb.h; y++) { volatile uint8_t *p = fb_line(y); for (uint32_t x = 0; x < fb.w; x++) px(p, x, 0); }
}
static void fb_text(int row, const char *s) {
    for (int gy = 0; gy < 16; gy++) {
        volatile uint8_t *p = fb_line((uint32_t)(Y0 + row * 16 + gy));
        uint32_t x = X0;
        for (int i = 0; i < COLS && s[i]; i++, x += 12) {
            int c = (unsigned char)s[i];
            uint16_t bits = (c >= 32 && c < 127) ? gly[c - 32][gy] : 0;
            for (int b = 0; b < 12; b++) px(p, x + (uint32_t)b, (bits >> (11 - b)) & 1 ? 0xFFFFFFFFu : 0);
        }
    }
}

/* ---------------- call chains ---------------- */
/* _etext: KOS arch.h */
extern int __real_genwait_wait(void *, const char *, unsigned int) __attribute__((weak));
extern int __wrap_genwait_wait(void *, const char *, unsigned int) __attribute__((weak));
extern int dc_cold_contains(uint32_t addr) __attribute__((weak));
extern int dc_cold_playing(void) __attribute__((weak));   /* stage play; reads a flag, no game memory (that could page) */
extern int dc_vm_resident(uint32_t va) __attribute__((weak));
extern uint32_t dc_vm_phys(uint32_t va, uint32_t *run) __attribute__((weak));
/* KOS wait primitives and the port's genwait wrapper: their frames say nothing about the caller (sizes from the
 * release link, rounded up; sem_wait / mutex_lock / cond_wait are inline wrappers of the timed forms) */
static const struct { const void *f; uint32_t n; } skipf[] = {
    { (const void *)__real_genwait_wait, 0x1E0 }, { (const void *)__wrap_genwait_wait, 0xD0 },
    { (const void *)sem_wait_timed, 0xD0 }, { (const void *)cond_wait_timed, 0x100 }, { (const void *)cond_wait, 0x10 },
    { (const void *)mutex_lock_timed, 0x290 }, { (const void *)thd_sleep, 0x80 } };
static int skip_pc(uint32_t a) {
    for (unsigned i = 0; i < sizeof skipf / sizeof skipf[0]; i++) {
        uint32_t f = (uint32_t)(uintptr_t)skipf[i].f;
        if (f && a - f < skipf[i].n) return 1;
    }
    return 0;
}
static int is_call(uint16_t op) {            /* jsr @Rn / bsr / bsrf Rn: PR = call + 4 */
    return (op & 0xF0FFu) == 0x400Bu || (op & 0xF000u) == 0xB000u || (op & 0xF0FFu) == 0x0003u;
}
static int code_word(uint32_t w) {
    if (w & 1) return 0;
    if (w >= 0x8C010004u && w < (uint32_t)(uintptr_t)&_etext) return is_call(*(const uint16_t *)(uintptr_t)(w - 4));
    /* paged code (.cold, overlay windows): the call is checked only in a resident page, read through its frame (a load
     * at the virtual address could page); floats 2.0..3.99 are 0x40xxxxxx words too */
    if (!(w - 0x40000000u < 0x01000000u && (!dc_cold_contains || dc_cold_contains(w))) && !(w - 0x60000000u < 0x01000000u)) return 0;
    if (!dc_vm_resident || !dc_vm_phys || !dc_vm_resident(w - 4)) return 0;
    uint32_t pa = dc_vm_phys(w - 4, NULL);              /* PAGED region: a page-table lookup, no side effect */
    return pa != 0xFFFFFFFFu && is_call(*(const uint16_t *)(uintptr_t)(0x80000000u | pa));
}
#define NCH 8
static int chain(const kthread_t *k, uint32_t *out) {
    int n = 0;
    uint32_t pc = k->context.pc, sp = k->context.r[15];
    uint32_t lo = (uint32_t)(uintptr_t)k->stack, hi = lo + (uint32_t)k->stack_size;
    if (pc != k->context.pr && !skip_pc(pc) && ((pc >= 0x8C010000u && pc < (uint32_t)(uintptr_t)&_etext) ||
        pc - 0x40000000u < 0x01000000u || pc - 0x60000000u < 0x01000000u)) out[n++] = pc;   /* preempted, not blocked */
    if (!k->stack || sp < lo || sp >= hi || (sp & 3)) return n;
    if (hi - sp > 4096) hi = sp + 4096;
    for (uint32_t a = sp; a < hi && n < NCH; a += 4) {
        uint32_t w = *(const uint32_t *)(uintptr_t)a;
        if (!code_word(w) || skip_pc(w)) continue;
        if (n && out[n - 1] == w) continue;
        out[n++] = w;
    }
    return n;
}
static int fmt_pc(char *b, uint32_t a) {       /* 6-7 chars */
    if ((a & 0xFF000000u) == 0x8C000000u) return sprintf(b, "%06lx", (unsigned long)(a & 0xFFFFFFu));
    if ((a & 0xFF000000u) == 0x40000000u) return sprintf(b, "c%06lx", (unsigned long)(a & 0xFFFFFFu));
    if ((a & 0xFF000000u) == 0x60000000u) return sprintf(b, "o%06lx", (unsigned long)(a & 0xFFFFFFu));
    return sprintf(b, "%08lx", (unsigned long)a);
}

/* ---------------- snapshot ---------------- */
extern uint32_t dc_ps2k_prof_ee(const kthread_t *k) __attribute__((weak));
extern int dc_ps2k_gate_of(const void *obj) __attribute__((weak));
extern int dc_ps2k_hang_hdr(char *b, int n) __attribute__((weak));
extern int dc_ps2k_cur_thread(void) __attribute__((weak));
extern int dc_dma_diag(char *b, int n) __attribute__((weak));
extern int dc_disc_diag(char *b, int n) __attribute__((weak));
extern int dc_disc_diag2(char *b, int n) __attribute__((weak));
extern int dc_disc_slow(void) __attribute__((weak));      /* the drive works on one read for more than 2 s */
extern int dc_pvr_diag(char *b, int n) __attribute__((weak));
extern int dc_pvr_diag2(char *b, int n) __attribute__((weak));
extern volatile uint32_t dc_cri_seen[2] __attribute__((weak));   /* dc_critick.c: game vblank ticks (stands still: no handler runs), main waits for one (1) */
#define MAXT 40
typedef struct { const kthread_t *k; char label[9], mholder[9]; int8_t prio, state; const void *obj; const char *msg; uint32_t ee;
                 int gate; uint8_t nch; uint32_t ch[NCH]; } snap_t;
static snap_t sn[MAXT];
static int nsn;
static int snap_cb(kthread_t *t, void *u) {
    (void)u;
    if (t == watch_thd || nsn >= MAXT) return 0;
    if (!strcmp(t->label, "[idle]") || !strcmp(t->label, "[reaper]")) return 0;
    snap_t *s = &sn[nsn++];
    s->k = t;
    snprintf(s->label, sizeof s->label, "%.8s", t == main_thd ? "main" : t->label);
    s->prio = (int8_t)t->prio; s->state = (int8_t)t->state;
    s->obj = t->state == STATE_WAIT ? t->wait_obj : NULL;
    s->msg = t->state == STATE_WAIT ? t->wait_msg : NULL;
    s->ee = dc_ps2k_prof_ee ? dc_ps2k_prof_ee(t) : 0;
    s->gate = s->obj && dc_ps2k_gate_of ? dc_ps2k_gate_of(s->obj) : 0;
    s->mholder[0] = 0;
    if (s->obj && s->msg && !strncmp(s->msg, "mutex_lock", 10)) {   /* owner's label now (IRQs masked: it cannot go) */
        const kthread_t *h = ((const mutex_t *)s->obj)->holder;
        snprintf(s->mholder, sizeof s->mholder, "%.8s", h ? (h == main_thd ? "main" : h->label) : "none");
    }
    s->nch = (uint8_t)chain(t, s->ch);
    return 0;
}
static const char *short_msg(const char *m) {
    static const char *const map[][2] = { { "sem_wait_timed", "semT" }, { "sem_wait", "sem" }, { "cond_wait_timed", "condT" },
        { "cond_wait", "cond" }, { "mutex_lock_timed", "mtxT" }, { "mutex_lock", "mtx" }, { "thd_sleep", "sleep" },
        { "dc_dma wait", "dmaW" }, { "dc_dma queue", "dmaQ" }, { "PVR wait ready", "pvrRy" },
        { "PVR wait render done", "pvrRn" }, { "DMA complete wait", "dmac" }, { "thd_join", "join" } };
    if (!m) return "-";
    for (unsigned i = 0; i < sizeof map / sizeof map[0]; i++) if (!strcmp(m, map[i][0])) return map[i][1];
    return m;
}
static void fmt_obj(char *b, const snap_t *s) {   /* 8 chars */
    const char *n;
    if (!s->obj) { strcpy(b, "-"); return; }
    if (s->gate) { sprintf(b, "gate%d", s->gate); return; }
    if (s->mholder[0]) { snprintf(b, 9, "m>%.6s", s->mholder); return; }
    if ((uintptr_t)s->obj == 0xFFFFFFFFu) { strcpy(b, "-"); return; }   /* thd_sleep */
    if ((n = name_of(s->obj))) { snprintf(b, 9, "%.8s", n); return; }
    sprintf(b, "%08lx", (unsigned long)(uintptr_t)s->obj);
}
static void fmt_ee(char *b, uint32_t e) {        /* "e1Ws12n" */
    if (!(e & 0xFF)) { b[0] = 0; return; }
    unsigned st = (e >> 8) & 0xFF, wt = (e >> 16) & 0xF;
    char c = (e >> 22) & 1 ? '*' : st == 1 ? 'R' : st == 2 ? 'r' : (st & 4) ? 'W' : (st & 8) ? 'S' : (st & 0x10) ? 'D' : '?';
    int o = sprintf(b, "e%lu%c", (unsigned long)(e & 0xFF), c);
    if (wt == 2) o += sprintf(b + o, "s%lu", (unsigned long)(e >> 24));
    else if (wt == 1) b[o++] = 'z';
    if ((e >> 20) & 1) b[o++] = 'n';
    if ((e >> 21) & 1) b[o++] = 'i';
    if ((e >> 23) & 1) b[o++] = 'm';
    b[o] = 0;
}
static char rl[ROWS][COLS + 8];
static int rn;
static void line(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
static void line(const char *fmt, ...) {
    if (rn >= ROWS) return;
    va_list ap; va_start(ap, fmt);
    vsnprintf(rl[rn++], sizeof rl[0], fmt, ap);
    va_end(ap);
}
static void chain_line(const char *tag, const snap_t *s, int from) {
    char b[COLS + 8]; int o = snprintf(b, sizeof b, "%-5.5s<", tag);
    for (int i = from; i < s->nch && o < COLS - 7; i++) { b[o++] = ' '; o += fmt_pc(b + o, s->ch[i]); }
    b[o] = 0;
    line("%s", b);
}
static void thread_line(const snap_t *s) {
    char ob[16], ee[16], c[2][12] = { "", "" };
    static const char stc[6] = { 'Z', 'R', 'r', 'W', '?', 'F' };
    fmt_obj(ob, s); fmt_ee(ee, s->ee);
    for (int i = 0; i < 2 && i < s->nch; i++) fmt_pc(c[i], s->ch[i]);
    line("%-6.6s %2d%c %-5.5s %-8.8s %-7.7s %s %s", s->label, s->prio, (unsigned)s->state < 6 ? stc[s->state] : '?',
         short_msg(s->msg), ob, ee, c[0], c[1]);
}
static uint32_t rep_no;
static const char *rep_tag = "HANG";            /* "TESTHANG": report requested by a test pad (dc_hw_report_test) */
#ifdef DC_BENCH
extern const char *dc_bench_row(int i);   /* BENCH=1 table (dc_bench.c) */
extern volatile int dc_bench_final;
#endif
static int build(const char *const *pre, int npre, uint32_t beat) {
    rn = 0;
#ifdef DC_BENCH
    for (int i = 0; !dc_bench_final && dc_bench_row(i); i++) line("%s", dc_bench_row(i));   /* stages done stay on screen; the whole table takes turns with the report */
#endif
    for (int i = 0; i < npre; i++) line("%s", pre[i]);
    char b[96];
    b[0] = 0; if (dc_ps2k_hang_hdr) dc_ps2k_hang_hdr(b, sizeof b);
    line("%s#%lu b%lu %lus %s", rep_tag, (unsigned long)rep_no, (unsigned long)beat, (unsigned long)(timer_ms_gettime64() / 1000), b);
    {   /* SH-4 DMAC and Holly DMA starts */
        volatile uint32_t *dmac = (volatile uint32_t *)0xFFA00000u;
        line("DMAOR%04lx C2 %04lx/%06lx C2D%lu AD%lu%lu GD%lu%lu MD%lu", (unsigned long)(dmac[0x40 / 4] & 0xFFFF),
             (unsigned long)(dmac[0x2C / 4] & 0xFFFF), (unsigned long)(dmac[0x28 / 4] & 0xFFFFFF),
             (unsigned long)(*(volatile uint32_t *)0xA05F6808u & 1), (unsigned long)(*(volatile uint32_t *)0xA05F7814u & 1),
             (unsigned long)(*(volatile uint32_t *)0xA05F7818u & 1), (unsigned long)(*(volatile uint32_t *)0xA05F7414u & 1),
             (unsigned long)(*(volatile uint32_t *)0xA05F7418u & 1), (unsigned long)(*(volatile uint32_t *)0xA05F6C18u & 1));
        line("IST N%08lx E%08lx X%08lx rev%lx/%lx", (unsigned long)*(volatile uint32_t *)0xA05F6900u,
             (unsigned long)*(volatile uint32_t *)0xA05F6908u, (unsigned long)*(volatile uint32_t *)0xA05F6904u,
             (unsigned long)(*(volatile uint32_t *)0xA05F8004u & 0xFFFF), (unsigned long)(*(volatile uint32_t *)0xA05F689Cu & 0xFF));   /* PVR and system bus revision */
    }
    { char d[64] = "", c[64] = ""; if (dc_dma_diag) dc_dma_diag(d, sizeof d); if (dc_disc_diag) dc_disc_diag(c, sizeof c);
      if (&dc_cri_seen) line("%s vs%lu w%lx", d, (unsigned long)dc_cri_seen[0], (unsigned long)dc_cri_seen[1]); else line("%s", d);
      line("%s", c); if (dc_disc_diag2) { dc_disc_diag2(c, sizeof c); line("%s", c); } }
    { char p[64] = "pvr -"; if (dc_pvr_diag) dc_pvr_diag(p, sizeof p); line("%s", p); if (dc_pvr_diag2) { dc_pvr_diag2(p, sizeof p); line("%s", p); } }
    for (uint32_t i = 0; &dc_holly_recs && i < dc_holly_recs; i++) {   /* first of each error bit */
        const dc_holly_rec_t *const r = &dc_holly_rec[i];
        line("E%lx st%lx.%lx n%lu/%lu s%lup%lu t%lx o%lx v%lx", (unsigned long)r->bits, (unsigned long)r->stage, (unsigned long)r->section, (unsigned long)r->scene,
             (unsigned long)r->draws, (unsigned long)r->set, (unsigned long)r->pass, (unsigned long)r->tgt, (unsigned long)r->o, (unsigned long)r->v);
    }
    line("perf %s", dc_hud_text && dc_hud_text()[0] ? dc_hud_text() : "-");
    /* threads: main, the EE token holder, every other thread not parked on its EE gate; gate-parked ones on one line */
    int cur = dc_ps2k_cur_thread ? dc_ps2k_cur_thread() : 0, done[MAXT] = { 0 };
    const snap_t *hold = NULL;
    for (int i = 0; i < nsn; i++) if (cur && (sn[i].ee & 0xFF) == (uint32_t)cur) hold = &sn[i];
    for (int i = 0; i < nsn; i++) if (sn[i].k == main_thd) {
        thread_line(&sn[i]); chain_line("main", &sn[i], 0); done[i] = 1;
    }
    if (hold && hold->k != main_thd) { thread_line(hold); chain_line("hold", hold, 0); done[hold - sn] = 1; }
    char g[COLS + 8]; int go = sprintf(g, "gate:"), ng = 0;
    for (int i = 0; i < nsn; i++) {
        if (done[i]) continue;
        if (sn[i].gate && (sn[i].ee & 0xFF) == (uint32_t)sn[i].gate && !((sn[i].ee >> 20) & 3)) {
            char ee[16]; fmt_ee(ee, sn[i].ee);
            if (go < COLS - 9) go += sprintf(g + go, " %s", ee);
            ng++;
            continue;
        }
        if (rn < ROWS - 1) thread_line(&sn[i]);
    }
    if (ng) line("%s", g);
    return rn;
}
#define FB_SOF1 (*(volatile uint32_t *)0xA05F8050u)  /* start address of the displayed field */
static uint32_t rep_sof;                       /* FB_SOF1 with the report on it */
/* Paint (and print) the report: pre lines (e.g. pvr_ta.c's PVR HANG) first, then the snapshot. Watcher thread or the
 * thread that calls it; the snapshot is taken with IRQs masked (threads do not move while their stacks are scanned). */
#ifdef DC_BENCH
static volatile int bench_rep;                 /* rows of the report the pass test ended in */
#endif
static void ser_room(uint64_t t0) {              /* a report is not dropped for want of room: at most 1 s in all, then as it comes */
    extern int dc_dbgio_room(void) __attribute__((weak));
    while (dc_dbgio_room && dc_dbgio_room() < 256 && !irq_inside_int() && timer_ms_gettime64() - t0 < 1000) ;
}
static void paint(const char *const *pre, int npre, uint32_t beat) {
#ifdef DC_BENCH
    if (bench_rep) return;                      /* the first one stays */
#endif
    int o = irq_disable();
    nsn = 0;
    thd_each(snap_cb, NULL);
    irq_restore(o);
    rep_no++;
    int n = build(pre, npre, beat);
    dc_hw_reported = 1;                         /* the perf line stops drawing over the report */
    if (!fb_pick()) { vid_set_start(0); fb_pick(); }   /* display off / unusable: KOS's own start, as before */
    rep_sof = FB_SOF1;
    if (fb.w >= 624 && fb.h >= 464) {
        fb_clear();
        for (int i = 0; i < n; i++) fb_text(i, rl[i]);
    }
    /* Serial, after the screen and through dbgio_write_str: it takes no lock and never waits (dc_dbgio.c). printf takes
     * the stdout lock, which a thread stuck inside printf holds for good. */
    const uint64_t t0 = timer_ms_gettime64();
    for (int i = 0; i < n; i++) { ser_room(t0); dbgio_write_str(rl[i]); dbgio_write_str("\n"); }
    for (int i = 0; i < nsn; i++) {             /* every thread's whole chain, full addresses */
        char b[192];
        int m = snprintf(b, sizeof b, "%s thread %-8.8s p%d s%d %.40s %p ee %08lx:", rep_tag, sn[i].label, sn[i].prio, sn[i].state,
                         sn[i].msg ? sn[i].msg : "-", sn[i].obj, (unsigned long)sn[i].ee);
        for (int j = 0; j < sn[i].nch; j++) m += snprintf(b + m, sizeof b - (size_t)m, " %08lx", (unsigned long)sn[i].ch[j]);
        snprintf(b + m, sizeof b - (size_t)m, "\n");
        ser_room(t0);
        dbgio_write_str(b);
    }
#ifdef DC_BENCH
    if (dc_bench_final) bench_rep = n;
#endif
}
#ifdef DC_BENCH
/* Black screen with these rows only (BENCH table at the end of the sweep). */
static void bench_screen(const char *const *l, int n) {
    dc_hw_reported = 1;
    if (!fb_pick()) { vid_set_start(0); fb_pick(); }
    if (fb.w < 624 || fb.h < 464) return;
    fb_clear();
    for (int i = 0; i < n && i < ROWS; i++) fb_text(i, l[i]);
}
static int bench_rows(const char **l) { int n = 0; while (n < ROWS && (l[n] = dc_bench_row(n))) n++; return n; }
void dc_bench_show(void) {                      /* game thread, before the pass test */
    const char *l[ROWS];
    bench_screen(l, bench_rows(l));
}
/* The pass test hung: report and table in turn, 15 s each. */
static void bench_hung(void) {
    const char *l[ROWS], *h[ROWS];
    int n = bench_rows(l), m = bench_rep;
    for (int i = 0; i < m; i++) h[i] = rl[i];
    for (int k = 0;; k ^= 1) {
        if (k) bench_screen(l, n); else bench_screen(h, m);
        uint64_t t = timer_ms_gettime64();
        while (timer_ms_gettime64() - t < 15000) ;
    }
}
/* BENCH sweep over: this thread (above every game thread) keeps the CPU, so the table stays on screen. */
static void bench_table(void) {
    const char *l[ROWS];
    int n = bench_rows(l);
    for (;;) {
        uint64_t t = timer_ms_gettime64();
        while (timer_ms_gettime64() - t < 500) ;    /* a render already queued flips first */
        bench_screen(l, n);
        t = timer_ms_gettime64();
        while (timer_ms_gettime64() - t < 5000) ;
    }
}
#endif
void dc_hw_report(const char *const *l, int n) {
    paint(l, n > 8 ? 8 : n, dc_hw_beat);
}

/* ---------------- fatal stop ---------------- */
static char *put_s(char *p, const char *e, const char *s) { while (*s && p < e) *p++ = *s++; *p = 0; return p; }
static char *put_x(char *p, const char *e, uint32_t v) {
    for (int k = 28; k >= 0 && p < e; k -= 4) *p++ = "0123456789abcdef"[(v >> k) & 15];
    *p = 0;
    return p;
}
/* The system is about to stop for good (CPU fault, KOS panic, assert, abort, fatal port trap): paint why. Any context,
 * exceptions included: no printf, heap, lock or scheduler. Leaves interrupts masked (no later flip replaces the text);
 * the caller stops. A fault calls it twice, before and after its register dump: the first reason and registers stay.
 * why = 0: repaint with the console text so far and keep that picture (later calls return: KOS's abort text and the
 * thread stack list would push the dump off the screen).
 * Rows: (BENCH=1: the table so far,) reason, registers (exceptions only), thread, perf line, then the last console text
 * (it names the trap). */
static void fatal_paint(const char *why, uint32_t addr) {
    static int calls, keep;
    static char head[3][COLS + 8];
    irq_disable();
    if (keep || ++calls > 4) return;            /* > 4: painting itself faults, no endless repaint */
    keep = !why;
    if (calls == 1) {
        char *p = head[0], *e = p + COLS;
        p = put_s(p, e, "FATAL "); p = put_s(p, e, why ? why : "?");
        if (addr) { p = put_s(p, e, " "); put_x(p, e, addr); }
        if (irq_inside_int()) {                 /* KOS: code << 16 | event; the context it saved */
            const irq_context_t *c = irq_get_context();
            p = head[1]; e = p + COLS;
            p = put_s(p, e, "ev "); p = put_x(p, e, (uint32_t)arch_irq_inside_int());   /* irq_inside_int() is a bool */
            p = put_s(p, e, " pc "); p = put_x(p, e, c->pc); p = put_s(p, e, " pr "); p = put_x(p, e, c->pr);
            p = put_s(p, e, " tea "); put_x(p, e, *(volatile uint32_t *)0xFF00000Cu);
        }
        const kthread_t *t = thd_get_current();
        p = head[2]; e = p + COLS;
        p = put_s(p, e, "thread "); p = put_s(p, e, t == main_thd ? "main" : ((uintptr_t)t >> 24) == 0x8C ? t->label : "?");
        p = put_s(p, e, " beat "); put_x(p, e, dc_hw_beat);
    }
    if (!gly_ok) gly_load();                    /* before dc_hw_watch_start: no disc transfer shares the ROM's bus yet */
    dc_hw_reported = 1;
    FB_R_CTRL |= 1;                             /* display on, not blanked */
    *(volatile uint32_t *)0xA05F80E8u &= ~8u;
    if (!fb_pick()) { vid_set_start(0); fb_pick(); }
    if (fb.w < 624 || fb.h < 464) return;
    fb_clear();
    int y = 0;                                  /* BENCH=1: table rows on top (at most 16, dc_bench.c) */
#ifdef DC_BENCH
    for (; y < ROWS - 11 && dc_bench_row(y); y++) fb_text(y, dc_bench_row(y));
#endif
    for (int i = 0; i < 3; i++) fb_text(y + i, head[i]);
    if (dc_hud_text) fb_text(y + 3, dc_hud_text());
    if (!dc_dbgio_tail) return;
    const int T0 = y + 5, TN = ROWS - T0;       /* console tail: wrapped at COLS, the last TN rows kept */
    int r = 0, x = 0, c;
    for (int i = 0; i < TN; i++) rl[i][0] = 0;
    for (uint32_t back = TN * COLS; back; back--) {
        if ((c = dc_dbgio_tail(back)) < 0 || c == '\r') continue;
        if (c == '\n' || x == COLS) { r = (r + 1) % TN; x = 0; rl[r][0] = 0; if (c == '\n') continue; }
        rl[r][x++] = (char)c; rl[r][x] = 0;
    }
    for (int i = 0; i < TN; i++) fb_text(T0 + i, rl[(r + 1 + i) % TN]);
}
extern void dc_dbgio_sync(void) __attribute__((weak));
void dc_hw_fatal(const char *why, uint32_t addr) {
    fatal_paint(why, addr);
    /* The queued text onto the line now, and all that follows straight to it: interrupts are off, so the ring no longer empties by
     * itself, and what did not fit was dropped (the dump's last lines name the fault). Bounded waits (dc_dbgio.c). */
    if (dc_dbgio_sync) dc_dbgio_sync();
}

/* Test hook, values 2..5 (tests/input/game/fatal_*.pad): really stop the way a fatal error would, to see the FATAL screen.
 * 2 illegal instruction (dc_fault_hook), 3 port trap (null virtual slot), 4 the same with our handler
 * for it removed (EXC_UNHANDLED_EXC path), 5 abort. Flycast does not raise address errors and stops at a slot illegal. */
static void fatal_test(uint32_t k) {
    extern void dc_mw_null_slot(const void *, const void *, int, const char *) __attribute__((weak));
    if (k == 2) __asm__ volatile(".word 0xfffd\n\tnop" : : : "memory");
    if (k == 3 && dc_mw_null_slot) dc_mw_null_slot(0, 0, 0, "test");
    if (k == 4) { irq_set_handler(EXC_ILLEGAL_INSTR, NULL, NULL); __asm__ volatile(".word 0xfffd\n\tnop" : : : "memory"); }
    if (k == 5) arch_abort();
}
/* Test hook (pads poke it: tests/input/game/hang_report.pad): 1 = paint a "TESTHANG" report now and keep the CPU for
 * 5 s (this thread is above every game thread, so no further frame replaces the painted one while the PNG is taken). */
volatile uint32_t dc_hw_report_test;
static void report_test(void) {
    uint64_t t = timer_ms_gettime64();
    while (timer_ms_gettime64() - t < 100) ;   /* a render already queued flips first */
    rep_tag = "TESTHANG";
    paint(NULL, 0, dc_hw_beat);
    rep_tag = "HANG";
    t = timer_ms_gettime64();
    while (timer_ms_gettime64() - t < 5000) ;
    dc_hw_reported = 0;                         /* a test report: the perf line resumes */
}
/* seconds without a frame before the report: a load from a slow disc, the update that ends a stage too, may hold one for long */
int dc_hw_limit(void) { return dc_hw_beat && dc_cold_playing && dc_cold_playing() ? 10 : 60; }
static void *watch(void *arg) {
    (void)arg;
    uint32_t last = 0;
    int still = 0, held = 0;
    for (;;) {
        thd_sleep(1000);
#ifdef DC_BENCH
        if (dc_bench_final == 1) bench_table();
        if (dc_bench_final) {                   /* the pass test draws no frames: 45 s at most when all is well. A hang outside a render wait, or after 20 timeouts in the stages, is reported here */
            static int pt; if (!pt) { pt = 1; still = 0; }
            if (!bench_rep && ++still >= 60) paint(NULL, 0, dc_hw_beat);
            if (bench_rep) bench_hung();
            continue;
        }
#endif
        if (dc_hw_report_test) { uint32_t k = dc_hw_report_test; dc_hw_report_test = 0; if (k == 1) report_test(); else fatal_test(k); }
        uint32_t b = dc_hw_beat;
        { static uint32_t tick; DC_CRUMB(CR_TICK, ++tick, b); }
        if (b != last) {
            /* A load of more than 60 s without a frame paints the report too. Frames are back and one of them replaced the
             * report on screen: the perf line resumes (it stayed off for the rest of the run before). */
            if (dc_hw_reported && FB_SOF1 != rep_sof) dc_hw_reported = 0;
            last = b; still = held = 0; continue;
        }
        /* A slow or repeated read is not a hang: it ends by itself, in the read or on the FATAL screen. Up to a minute of it does not count;
         * then the report comes (its "gd" line tells the repeats) and the read goes on under it. */
        if (dc_disc_slow && dc_disc_slow() && held < 60) { held++; continue; }
        int trig = dc_hw_limit();
        if (++still >= trig && (still - trig) % 10 == 0) paint(NULL, 0, b);
    }
    return NULL;
}
void dc_hw_watch_start(void) {
    main_thd = thd_get_current();
    gly_init();
    extern semaphore_t _g1_ata_sem;
    dc_hw_name(&_g1_ata_sem, "g1ata");
    /* 8 KiB (was the KOS default 32 KiB): the report's frame is ~0.6 KiB, its tables are static */
    static const kthread_attr_t at = { .create_detached = true, .stack_size = 8192, .prio = 1, .label = "hwwatch" };
    watch_thd = dc_thd_create(&at, watch, NULL);   /* above every port thread: a spinning thread cannot starve it */
    extern void dc_hud_start(void) __attribute__((weak));
    if (dc_hud_start) dc_hud_start();           /* perf line: its vblank handler after KOS PVR's (sees each flip at once) */
}
