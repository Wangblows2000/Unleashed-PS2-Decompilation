/* Host test of src/platform/dc_gdread.h: a fake BIOS + drive + G1 DMA with simulated time and interrupts (single-threaded: whatever sleeps
 * lets time pass and the interrupts of that time run). The fake answers a finished command once, then "not found", as the BIOS does.
 * Run by gdread_host.sh, with controls: copies of the header with one property broken, which must fail. */
#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <sys/mman.h>
/* ---- the KOS names used ---- */
typedef struct { int n; } semaphore_t;
typedef int irq_mask_t;
typedef int32_t gdc_cmd_hnd_t;
typedef enum { CD_CMD_PIOREAD = 16, CD_CMD_DMAREAD = 17, CD_CMD_GETTOC2 = 19, CD_CMD_INIT = 24 } cd_cmd_code_t;
enum { CD_CMD_FAILED = -1, CD_CMD_NOT_FOUND, CD_CMD_PROCESSING, CD_CMD_COMPLETED, CD_CMD_STREAMING, CD_CMD_BUSY };
typedef struct { int32_t err1, err2; uint32_t size; int ata; } cd_cmd_chk_status_t;
typedef struct { uint32_t start_sec; size_t num_sec; void *buffer; uint32_t is_test; } cd_read_params_t;
enum { ASIC_EVT_GD_DMA = 1, ASIC_EVT_GD_DMA_OVERRUN, ASIC_EVT_GD_DMA_ILLADDR, ASIC_IRQB = 0, CDROM_READ_DEFAULT = -1 };
semaphore_t _g1_ata_sem = { 1 };
static uint64_t now_us;
static int in_irq, irqs_off, nbad;
static void (*vbl)(uint32_t, void *), (*dma_h)(uint32_t, void *);
#define BAD(...) do { nbad++; printf("  BAD: " __VA_ARGS__); printf("\n"); } while (0)
static irq_mask_t irq_disable(void) { return irqs_off++; }
static void irq_restore(irq_mask_t o) { irqs_off = o; }
static void sem_init(semaphore_t *s, int n) { s->n = n; }
static void sem_signal(semaphore_t *s) { s->n++; }
static int sem_trywait(semaphore_t *s) { if (s->n > 0) { s->n--; return 0; } return -1; }
static void thd_schedule(bool f) { (void)f; }
static void pass(uint32_t us);
static int sem_wait_timed(semaphore_t *s, unsigned ms) {
    for (unsigned i = 0; i < ms * 10 && s->n <= 0; i++) pass(100);
    return sem_trywait(s);
}
static void sem_wait(semaphore_t *s) { if (sem_trywait(s)) { printf("DEADLOCK: semaphore\n"); exit(2); } }
static void thd_sleep(unsigned ms) { if (irqs_off) BAD("sleep with interrupts off"); for (unsigned i = 0; i < ms * 10; i++) pass(100); }
static uint64_t timer_ms_gettime64(void) { return now_us / 1000; }
static uint64_t timer_us_gettime64(void) { if (!irqs_off) pass(5); return now_us; }
static void dcache_inval_range(uintptr_t a, uint32_t n) { (void)a; (void)n; }
static void *dma_d;
static void asic_evt_set_handler(int e, void (*h)(uint32_t, void *), void *d) { if (e == ASIC_EVT_GD_DMA) { dma_h = h; dma_d = d; } }
static void asic_evt_enable(int e, int l) { (void)e; (void)l; }
static void vblank_handler_add(void (*h)(uint32_t, void *), void *d) { (void)d; vbl = h; }
/* ---- drive ---- */
enum { M_OK, M_FAIL, M_HALF, M_SHORT, M_LATE, M_HANG, M_DEAD, M_CHG, M_NOSEND, M_GONE, M_GONEOK, M_RECOV, M_EARLY };
static struct { int mode, first, count, err; uint64_t until; } plan;   /* DMA reads number first .. first + count - 1 of the run go wrong (until: up to that time) */
/* The DMA-end interrupt: as it should be; never; twice; half way through the DMA; 5 ms late (into the next command); every 3 ms, whatever runs. */
enum { Q_OK, Q_NEVER, Q_TWICE, Q_EARLY, Q_LATE, Q_STORM, Q_N };
static int irq_kind; static uint64_t irq_at;
static int nread, ninit, attention, tail_us;                    /* tail_us: the BIOS needs that long after the DMA's end */
static uint64_t done_at;
static struct { int id, cmd, st, mode; uint64_t due; cd_read_params_t p; } C;   /* st: 0 idle, 1 processing, 2 done, -1 failed */
static struct { int on; uint8_t *d; uint32_t fad, n, pos; uint64_t t; } D;  /* the G1 DMA */
static int dead, next_id = 1;
static uint32_t reg_en, reg_st, lost_reg;
static volatile uint32_t *reg(uint32_t a) { return a == 0xA05F7414u ? &reg_en : a == 0xA05F7418u ? &reg_st : &lost_reg; }
#define GD_REG(a) (*reg(a))
static uint8_t *mem;                                            /* the buffers, at their "physical" address and its P1 / P2 aliases */
static uint8_t sect(uint32_t fad, uint32_t o) { uint32_t x = fad * 2654435761u + o * 40503u; return (uint8_t)(x >> 13 ^ x >> 21); }
static void fire(void) { if (dma_h && !in_irq) { in_irq = 1; irqs_off++; dma_h(0, dma_d); irqs_off--; in_irq = 0; } }
static void dma_run(void) {                                     /* 1 sector / ms */
    if (!D.on) return;
    if (!reg_en) { D.on = 0; reg_st = 0; return; }
    while (D.pos < D.n && now_us >= D.t + 1000) {
        for (uint32_t i = 0; i < 2048; i++) D.d[D.pos * 2048 + i] = sect(D.fad + D.pos, i);
        D.pos++; D.t += 1000;
        if (irq_kind == Q_EARLY && D.pos == D.n / 2) fire();
        if (C.mode == M_EARLY && D.pos == 2 && C.st == 1) C.st = 2;   /* told "completed" some 25 ms before the last byte */
    }
    if (D.pos == D.n) {
        D.on = 0; reg_st = 0;
        if (C.st == 1 && C.cmd == CD_CMD_DMAREAD && C.mode != M_HANG && C.mode != M_DEAD) {
            if (tail_us) done_at = now_us + (uint64_t)tail_us; else C.st = C.mode == M_HALF || C.mode == M_RECOV ? -1 : C.mode == M_GONEOK ? 0 : 2;
            if (C.mode != M_HALF) {
                if (irq_kind == Q_LATE) irq_at = now_us + 5000;
                else if (irq_kind != Q_NEVER && irq_kind != Q_EARLY) { fire(); if (irq_kind == Q_TWICE) fire(); }
            }
        }
    }
}
static void pass(uint32_t us) {
    static uint64_t lv;
    if (irqs_off || in_irq) { now_us += us; return; }
    now_us += us;
    if (C.st == 1 && now_us >= C.due) {
        if (C.cmd != CD_CMD_DMAREAD) { C.st = 2; if (C.cmd == CD_CMD_INIT) { if (attention) { attention--; C.st = -1; } } }
        else if (C.mode == M_FAIL || C.mode == M_CHG || C.mode == M_GONE) { C.st = C.mode == M_GONE ? 0 : -1; }
        else if (!D.d) {
            if (!reg_en) { nbad++; printf("  BAD: G1 DMA left disabled\n"); reg_en = 1; }   /* (this BIOS does not set it itself) */
            D.on = 1; reg_st = 1; D.d = (uint8_t *)C.p.buffer; D.fad = C.p.start_sec; D.pos = 0; D.t = now_us;
            D.n = C.mode == M_HALF || C.mode == M_SHORT ? (uint32_t)C.p.num_sec / 2 : (uint32_t)C.p.num_sec;
            if (C.mode == M_HANG || C.mode == M_DEAD) D.t = now_us + 60000000;    /* it would still write, a minute later */
        }
    }
    if (done_at && now_us >= done_at) { done_at = 0; if (C.st == 1) C.st = C.mode == M_HALF ? -1 : 2; }
    dma_run();
    if (irq_at && now_us >= irq_at) { irq_at = 0; fire(); }
    static uint64_t ls; if (irq_kind == Q_STORM && now_us - ls >= 3000) { ls = now_us; fire(); }
    if (now_us - lv >= 16683) { lv = now_us; if (vbl) { in_irq = 1; irqs_off++; vbl(0, 0); irqs_off--; in_irq = 0; } }
}
static int syscall_gdrom_send_command(cd_cmd_code_t c, void *p) {
    if (!irqs_off) BAD("BIOS call with interrupts on");
    if (dead || C.st == 1) return 0;
    memset(&C, 0, sizeof C);
    if (c == CD_CMD_DMAREAD) {
        nread++;
        if (nread >= plan.first && nread < plan.first + plan.count && (!plan.until || now_us < plan.until)) C.mode = plan.mode;
        if (C.mode == M_NOSEND) return 0;
        C.p = *(cd_read_params_t *)p; if (D.on && C.mode != M_DEAD) BAD("a read sent while a DMA runs"); D.on = 0; reg_st = 0; D.d = 0;
        if (C.mode == M_CHG) { attention = 2; plan.count = 1; }
    }
    if (c == CD_CMD_INIT) ninit++;
    C.id = next_id++; C.cmd = c; C.st = 1;
    C.due = now_us + (C.mode == M_LATE ? 12000000 : 70000);
    return C.id;
}
static void syscall_gdrom_exec_server(void) { if (!irqs_off) BAD("BIOS call with interrupts on"); }
static int syscall_gdrom_check_command(int h, cd_cmd_chk_status_t *s) {
    if (!irqs_off) BAD("BIOS call with interrupts on");
    if (h != C.id || !C.st) return CD_CMD_NOT_FOUND;
    if (C.st == 1) return CD_CMD_PROCESSING;
    const int r = C.st == 2 ? CD_CMD_COMPLETED : CD_CMD_FAILED;
    if (r == CD_CMD_FAILED) { s->err1 = C.cmd == CD_CMD_INIT || C.mode == M_CHG ? 6 : C.mode == M_RECOV ? 1 : plan.err; s->err2 = 17; }
    C.st = 0;                                                   /* told once */
    return r;
}
static int syscall_gdrom_abort_command(int h) { if (h == C.id && C.mode != M_DEAD) C.st = 0; if (C.mode == M_DEAD) dead = 1; return 0; }
static void syscall_gdrom_reset(void) { dead = 0; C.st = 0; }
static void syscall_gdrom_init(void) {}
static int cdrom_change_datatype(int a, int b, int c) { (void)a; (void)b; (void)c; if (_g1_ata_sem.n != 1) BAD("sector mode with the bus held"); return 0; }
#ifndef GDREAD
#define GDREAD "../../src/platform/dc_gdread.h"
#endif
#include GDREAD

static uint8_t *P1(uint32_t off) { return (uint8_t *)(uintptr_t)(0x8C000000u + off); }
static int good(uint32_t off, uint32_t lba, uint32_t n) {
    for (uint32_t s = 0; s < n; s++) for (uint32_t i = 0; i < 2048; i++) if (mem[off + s * 2048 + i] != sect(lba + 150 + s, i)) return 0;
    return 1;
}
static int notes, out_ms, quiet; static uint32_t accepted; static void note(int rc, int k, uint32_t l, uint32_t n) { (void)rc; (void)k; (void)l; (void)n; notes++; }
static int run(const char *nm, int mode, int count, int err, int want_rc, int min_retry) {
    int fail = nbad;
    for (int which = 1; which <= 3 && nbad == fail; which++) {  /* the code page before, the music read, the code page after it goes wrong */
        memset(&gd_st, 0, sizeof gd_st); notes = 0; nread = 0; ninit = 0; attention = 0; dead = 0;
        plan.mode = mode; plan.first = which; plan.count = count; plan.err = err;
        plan.until = out_ms ? now_us + (uint64_t)out_ms * 1000 : 0;
        static const struct { uint32_t off, lba, n; } R[3] = { { 0x10000, 81000, 26 }, { 0x40000, 240000, 32 }, { 0x20000, 81090, 31 } };
        for (int k = 0; k < 3; k++) {
            memset(mem + R[k].off, 0x55, R[k].n * 2048);
            const uint64_t t = now_us;
            const int rc = gd_read_sure(R[k].lba, R[k].n, P1(R[k].off), 1, note, 0, GD_TRIES);
            if (want_rc && k + 1 == which && (now_us - t < 28000000 || now_us - t > 240000000)) BAD("%s: given up after %u ms", nm, (unsigned)((now_us - t) / 1000));
            if (want_rc && k + 1 == which) { if (rc != want_rc) BAD("%s: read %d: rc %d, want %d", nm, k + 1, rc, want_rc); break; }
            if (rc) BAD("%s: read %d: rc %d (%s)", nm, k + 1, rc, gd_name[-rc]);
            else if (!good(R[k].off, R[k].lba, R[k].n)) BAD("%s: read %d called good, data wrong", nm, k + 1);
            if (now_us - t > 300000000) BAD("%s: read %d took %u s", nm, k + 1, (unsigned)((now_us - t) / 1000000));
        }
        if (notes < min_retry) BAD("%s: %d repeats counted, want %d", nm, notes, min_retry);
        const uint64_t t = now_us;                              /* a minute later: has a DMA given up on written after all? */
        for (int k = 0; k < 3; k++) memset(mem + R[k].off, 0x77, R[k].n * 2048);
        while (now_us - t < 70000000) pass(5000);
        for (int k = 0; k < 3; k++) for (uint32_t i = 0; i < R[k].n * 2048; i++) if (mem[R[k].off + i] != 0x77) { BAD("%s: late DMA into a buffer in use", nm); k = 3; break; }
        if (_g1_ata_sem.n != 1 || irqs_off) BAD("%s: bus or interrupts left locked", nm);
        accepted = gd_st.lost + gd_st.failed;
        if (which == 1 && !quiet) printf("%-22s repeats %d, drive starts %d, resets %u, last err %d/%d\n", nm, notes, ninit, gd_st.resets, gd_st.err1, gd_st.err2);
    }
    return nbad - fail;
}
int main(void) {
    void *a = mmap((void *)0x0C000000, 0x100000, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (a != (void *)0x0C000000) { printf("no memory at 0x0C000000\n"); return 3; }
    mem = a;
    for (uint32_t v = 0x8C000000u; v; v = v == 0x8C000000u ? 0xAC000000u : 0) {
        void *m = mremap(a, 0, 0x100000, MREMAP_MAYMOVE | MREMAP_FIXED, (void *)(uintptr_t)v);
        if (m != (void *)(uintptr_t)v) { printf("no alias at %08x\n", v); return 3; }
    }
    reg_en = 1;
    gd_setup();
    if (gd_reinit()) BAD("drive start");
    run("all good", M_OK, 0, 0, 0, 0);
    static const char *const qn[Q_N] = { "", "never", "twice", "early", "late", "always" };
    quiet = 1;
    for (int q = 1; q < Q_N; q++) {                             /* the interrupt goes wrong, the reads must not notice */
        const int b = nbad; uint64_t sum = 0;
        irq_kind = q;
        run(qn[q], M_OK, 0, 0, 0, 0); if (notes) BAD("interrupt %s: %d repeats", qn[q], notes);
        for (int k = 0; k < 20; k++) { for (int i = 0; i < 7 * k; i++) pass(337); const uint64_t t = now_us; gd_read(1000, 8, P1(0x10000), 1); sum += now_us - t - 78000; }
        if (sum / 20 > 17000) BAD("interrupt %s: %u us lost", qn[q], (unsigned)(sum / 20));
        run(qn[q], M_FAIL, 1, 3, 0, 1); run(qn[q], M_HALF, 1, 3, 0, 1); run(qn[q], M_SHORT, 1, 0, 0, 1); run(qn[q], M_HANG, 1, 0, 0, 1);
        run(qn[q], M_DEAD, 1, 0, 0, 1); run(qn[q], M_CHG, 1, 6, 0, 1);
        printf("DMA interrupt %-8s read ends %u us later on average%s\n", qn[q], (unsigned)(sum / 20), nbad > b ? "  FAULT" : "");
    }
    irq_kind = Q_OK; quiet = 0;
    for (int late = 0; late <= 3000; late += 1500) {            /* time from the DMA's end to the thread */
        uint64_t sum = 0;
        tail_us = late; plan.count = 0;
        for (int k = 0; k < 40; k++) { for (int i = 0; i < 7 * k; i++) pass(337); const uint64_t t = now_us; gd_read(1000, 8, P1(0x10000), 1); sum += now_us - t - 78000 - (uint64_t)late; }
        printf("BIOS ready %d us after the DMA: read ends %u us later on average\n", late, (unsigned)(sum / 40));
        if (sum / 40 > 2500) BAD("time lost at the end of a DMA");
    }
    tail_us = 0;
    run("failed once", M_FAIL, 1, 3, 0, 1);
    run("failed 4 times", M_FAIL, 4, 3, 0, 4);
    run("half, then failed", M_HALF, 1, 3, 0, 1);
    run("short, 'completed'", M_SHORT, 2, 0, 0, 2);
    run("answer lost", M_GONE, 1, 0, 0, 1);
    run("answer lost, data there", M_GONEOK, 1, 0, 0, 0); if (notes || accepted != 1) BAD("a good read repeated or not counted");
    run("recovered error", M_RECOV, 1, 1, 0, 0); if (notes || accepted != 1) BAD("a recovered read repeated or not counted");
    run("told too early", M_EARLY, 1, 0, 0, 0); if (notes) BAD("a running DMA was given up");
    out_ms = 14000; run("not ready for 14 s", M_FAIL, 99, 2, 0, 4); run("errors for 14 s", M_FAIL, 99, 3, 0, 4); out_ms = 0;
    run("late (12 s)", M_LATE, 3, 0, 0, 0); if (notes) BAD("a slow healthy read was given up");
    run("never ends", M_HANG, 1, 0, 0, 1);
    run("never ends, no abort", M_DEAD, 2, 0, 0, 2);
    run("disc changed", M_CHG, 1, 6, 0, 1);
    run("not accepted once", M_NOSEND, 1, 0, 0, 0);
    run("not accepted for 1.2 s", M_NOSEND, 1200, 0, 0, 1);
    run("always failing", M_FAIL, 99, 3, GD_FAILED, 9);
    run("never ends, ever", M_DEAD, 99, 0, GD_TIMEOUT, 4);
    for (int k = 0; k < 6; k++) {                               /* music: one try a call, no pause on the drive's thread */
        plan.mode = M_FAIL; plan.first = 0; plan.count = 1 << 30; plan.err = 3; plan.until = 0; ninit = 0; notes = 0;
        const uint64_t t = now_us; const int rc = gd_read_sure(5000, 32, P1(0x40000), 1, note, k, k + 1);
        if (rc != GD_FAILED || notes != 1 || ninit != (k == 2) || now_us - t > 400000) BAD("one try %d: rc %d, %d tries, %d drive starts, %u ms", k, rc, notes, ninit, (unsigned)((now_us - t) / 1000));
    }
    if (_g1_ata_sem.n != 1) BAD("bus semaphore %d", _g1_ata_sem.n);
    printf(nbad ? "gdread: FAIL (%d)\n" : "gdread: PASS\n", nbad);
    return nbad != 0;
}
