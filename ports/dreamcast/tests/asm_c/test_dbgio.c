/* Host test of src/platform/dc_dbgio.c (interrupt-driven SCIF console): tests/asm_c/test_dbgio.sh.
 * dc_dbgio.c is compiled against a model of the SH7750 SCIF transmitter with flycast's semantics
 * (core/hw/sh4/modules/serial.cpp): 16-byte TX FIFO + shift register, a byte every F ticks, TEND set when the shift
 * register finishes with the FIFO empty, TDFE set (and not clearable) at FIFO <= trigger (8), status bits cleared only
 * by a 0 written after a read that saw them set, TXI = TDFE && TIE. Every register access advances time 0..3 ticks;
 * interrupts are taken whenever the CPU unmasks (irq_restore) and while the "thread" idles.
 * Random calls, per seed:
 *  - thread writes (lowercase + '\n', xlat random, sizes up to 1.5 rings), checked return count;
 *  - nested writes from interrupt context (uppercase only) at random unmask points, and masked writes from the thread:
 *    on return everything written so far must be on the line (FIFO empty, transmitter idle, TEND);
 *    (nested writes come only at unmask points inside dc_dbgio calls, not during idles)
 *  - idles long enough to send everything: the line must have sent everything with no further call (TXI drain);
 *  - flushes: same postcondition;
 * Every byte leaving the shift register is checked as it goes: the thread's bytes in order with '\n' -> "\r\n" when
 * xlat, each nested write contiguous and in order. Then a dead transmitter: a write must give up (-1, EIO) after the
 * long bound, the next one after the short bound, and the line recovers when it moves again. Then dc_dbgio_sync
 * (exit): writes synchronous. Prints "test: OK ..." or the first failure (exit 1). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>

/* ---- KOS declarations used by dc_dbgio.c ---- */
typedef uint32_t irq_mask_t;
typedef int irq_t;
typedef struct { int unused; } irq_context_t;
typedef void (*irq_hdl_t)(irq_t, irq_context_t *, void *);
#define EXC_SCIF_TXI 0x0760
#define IRQ_SRC_SCIF 8
#define IRQ_PRIO_MASKED 0
typedef struct dbgio_handler {
    const char *name;
    int (*detected)(void);
    int (*init)(void);
    int (*shutdown)(void);
    int (*set_irq_usage)(int mode);
    int (*flush)(void);
    int (*write_buffer)(const uint8_t *data, int len, int xlat);
    int (*read_buffer)(uint8_t *data, int len);
} dbgio_handler_t;

static void fail(const char *m);
static uint64_t rng;
static uint32_t rnd(uint32_t n) { rng ^= rng << 13; rng ^= rng >> 7; rng ^= rng << 17; return n ? (uint32_t)(rng % n) : 0; }

/* ---- SCIF transmitter model ---- */
static uint8_t fifo[16]; static int fhead, fcount, transmitting, shift_left, frozen;
static uint16_t sr = 0x60, last_read, scr = 0x30;
static int F;                                   /* ticks per byte */
static unsigned long long accesses;
static void out_byte(uint8_t c);
static void tick(int n) {
    while (n-- > 0) {
        if (!transmitting || frozen) continue;
        if (--shift_left > 0) continue;
        if (!fcount) { sr |= 0x40; last_read &= ~0x40; transmitting = 0; continue; }   /* TEND */
        uint8_t c = fifo[fhead]; fhead = (fhead + 1) & 15; fcount--;
        out_byte(c); shift_left = F;
        if (fcount <= 8) { sr |= 0x20; last_read &= ~0x20; }                               /* TDFE */
    }
}
static void acc(void) { accesses++; tick((int)rnd(4)); }
static void hw_put(uint8_t c) {
    acc();
    if (!fcount && !transmitting) { out_byte(c); transmitting = 1; shift_left = F; sr |= 0x20; last_read &= ~0x20; }
    else if (fcount < 16) { fifo[(fhead + fcount) & 15] = c; fcount++; }
    else fail("byte written to a full TX FIFO (lost)");
}
static uint16_t hw_sr_get(void) { acc(); last_read = sr; return sr; }
static void hw_sr_set(uint16_t v) {
    acc();
    uint16_t d = (uint16_t)(v | ~0x00f3u | ~last_read);
    if (fcount <= 8) d |= 0x20;
    sr &= d; last_read &= d;
}
static uint16_t hw_scr_get(void) { acc(); return scr; }
static void hw_scr_set(uint16_t v) { acc(); scr = v; }
static uint32_t hw_txcount(void) { acc(); return (uint32_t)fcount; }
#define TX_PUT(c)  hw_put(c)
#define SR_GET()   hw_sr_get()
#define SR_SET(v)  hw_sr_set(v)
#define SCR_GET()  hw_scr_get()
#define SCR_SET(v) hw_scr_set(v)
#define TXCOUNT()  hw_txcount()

/* ---- CPU interrupt model ---- */
static irq_mask_t cpu_sr; static int in_int; static irq_hdl_t txi_hdl; static unsigned prio_scif;
static void deliver(void);
static int idling;   /* idle(): the thread is busy elsewhere, only the TXI interrupt runs */
static irq_mask_t irq_disable(void) { irq_mask_t o = cpu_sr; cpu_sr |= 0xF0u; return o; }
static void irq_restore(irq_mask_t o) { cpu_sr = o; if (!(cpu_sr & 0xF0u)) deliver(); }
static int irq_inside_int(void) { return in_int; }
static int irq_set_handler(irq_t code, irq_hdl_t h, void *d) { (void)d; if (code != EXC_SCIF_TXI) fail("handler code"); txi_hdl = h; return 0; }
static void irq_set_priority(int src, unsigned p) { if (src != IRQ_SRC_SCIF) fail("prio src"); prio_scif = p; }
static unsigned irq_get_priority(int src) { (void)src; return prio_scif; }

/* ---- KOS dbgio ---- */
static int k_ok(void) { return 0; }
static int k_det(void) { return 1; }
static int k_irq(int m) { (void)m; return 0; }
static int k_rd(uint8_t *d, int l) { (void)d; (void)l; return 0; }
dbgio_handler_t dbgio_scif = { "scif", k_det, k_ok, k_ok, k_irq, k_ok, NULL, k_rd };
static dbgio_handler_t *dev = &dbgio_scif, *added;
static const char *dbgio_dev_get(void) { return dev->name; }
static int dbgio_add_handler(dbgio_handler_t *h) { added = h; return 0; }
static int dbgio_dev_select(const char *n) { if (!added || strcmp(n, added->name) || added->init()) return -1; dev = added; return 0; }
static void (*exit_fn)(void);
static int host_atexit(void (*f)(void)) { exit_fn = f; return 0; }
#define atexit host_atexit

#define DC_DBGIO_HOST 1
#include DBGIO_SRC

/* ---- expected streams and the per-byte check ---- */
static uint8_t *M, *N; static size_t mlen, mcap, nlen, ncap, pm, pn, out_total;
typedef struct { size_t start, len; } call_t;
static call_t *calls; static size_t ncalls, ccap, ci, in_call_rem;
static const char *phase = "init";
static void fail(const char *m) {
    fprintf(stderr, "test: FAIL [%s] %s (out %zu, main %zu/%zu, nested %zu/%zu)\n", phase, m, out_total, pm, mlen, pn, nlen);
    exit(1);
}
static int checking = 1;
static void out_byte(uint8_t c) {
    out_total++;
    if (!checking) return;
    if (in_call_rem) { if (pn >= nlen || c != N[pn]) fail("nested write interrupted or wrong byte"); pn++; in_call_rem--; return; }
    if (isupper(c)) {
        if (ci >= ncalls || calls[ci].start != pn) fail("nested byte out of order");
        if (c != N[pn]) fail("nested byte wrong");
        in_call_rem = calls[ci].len - 1; ci++; pn++; return;
    }
    if (pm >= mlen || c != M[pm]) { fprintf(stderr, "byte %02x expected %02x\n", c, pm < mlen ? M[pm] : 0); fail("thread byte wrong / out of order"); }
    pm++;
}
static void grow(uint8_t **b, size_t *cap, size_t need) { if (need > *cap) { *cap = need * 2; *b = realloc(*b, *cap); } }
static void line_idle(const char *what) {   /* everything written so far has left the shift register */
    if (fcount || transmitting || !(sr & 0x40)) fail(what);
    if (pm != mlen || pn != nlen) fail(what);
}
/* nested write returned: the thread's interrupted write may be partly queued (its rest is not written yet), so only
 * the nested bytes are checked as sent, and the line idle (everything queued so far is out) */
static void nested_idle(const char *what) {
    if (fcount || transmitting || !(sr & 0x40) || pn != nlen) fail(what);
}

static int nest_p = 300;   /* 1 in nest_p unmask points takes a nested interrupt-context write */
static unsigned long n_nested, n_isr;
static void nested_write(void) {
    uint8_t b[64]; int l = 1 + (int)rnd(64);
    for (int i = 0; i < l; i++) b[i] = (uint8_t)('A' + rnd(26));
    grow(&N, &ncap, nlen + (size_t)l);
    memcpy(N + nlen, b, (size_t)l);
    if (ncalls == ccap) { ccap = ccap ? ccap * 2 : 1024; calls = realloc(calls, ccap * sizeof *calls); }
    calls[ncalls].start = nlen; calls[ncalls].len = (size_t)l; ncalls++; nlen += (size_t)l;
    int r = dev->write_buffer(b, l, (int)rnd(2));
    if (r != l) fail("nested write count");
    nested_idle("nested (interrupt-context) write returned before its bytes were on the line");
    n_nested++;
}
static void deliver(void) {
    if (in_int) return;
    for (int storm = 0; ; storm++) {
        if (storm > 1000) fail("TXI storm (TDFE never cleared)");
        if (txi_hdl && prio_scif && (scr & 0x80) && (sr & 0x20)) {
            in_int = 1; irq_mask_t o = cpu_sr; cpu_sr |= 0xF0u;
            txi_hdl(EXC_SCIF_TXI, NULL, NULL); n_isr++;
            cpu_sr = o; in_int = 0; continue;
        }
        break;
    }
    if (checking && !idling && dev != &dbgio_scif && !rnd((uint32_t)nest_p)) {
        in_int = 1; irq_mask_t o = cpu_sr; cpu_sr |= 0xF0u;
        nested_write();
        cpu_sr = o; in_int = 0;
    }
}
static void idle(long n) { idling = 1; while (n-- > 0) { tick(1); deliver(); } idling = 0; }

static void thread_write(int masked) {
    int big = !rnd(20);
    int len = big ? (int)rnd(DC_DBGIO_RING * 3 / 2) : (int)rnd(200);
    int xlat = (int)rnd(2);
    uint8_t *b = malloc((size_t)len + 1);
    size_t exp = 0;
    grow(&M, &mcap, mlen + 2 * (size_t)len + 1);
    for (int i = 0; i < len; i++) {
        b[i] = rnd(8) ? (uint8_t)('a' + rnd(26)) : '\n';
        if (xlat && b[i] == '\n') { M[mlen + exp++] = '\r'; }
        M[mlen + exp++] = b[i];
    }
    mlen += exp;
    irq_mask_t o = 0; if (masked) o = irq_disable();
    int r = dev->write_buffer(b, len, xlat);
    if (r != (int)exp) fail("thread write count");
    if (masked) { line_idle("masked write returned before its bytes were on the line"); irq_restore(o); }
    free(b);
}

int main(int argc, char **argv) {
    long steps = argc > 1 ? atol(argv[1]) : 20000; unsigned seed = argc > 2 ? (unsigned)atoi(argv[2]) : 1;
    rng = 0x9E3779B97F4A7C15ull ^ ((uint64_t)seed * 0x100000001B3ull); rnd(1);
    F = 3 + (int)rnd(38); nest_p = 50 + (int)rnd(500);
    /* before init: KOS device (not ours): nothing to test; init switches */
    if (dc_dbgio_init() != 1 || dev == &dbgio_scif) fail("init did not switch");
    if (!txi_hdl || !prio_scif || !exit_fn) fail("init: handler/priority/atexit");
    phase = "random";
    unsigned long n_w = 0, n_mw = 0, n_drain = 0, n_fl = 0;
    for (long s = 0; s < steps; s++) {
        uint32_t a = rnd(100);
        if (a < 70) { thread_write(0); n_w++; }
        else if (a < 74) { thread_write(1); n_mw++; }
        else if (a < 84) {   /* long enough to send everything pending: TXI alone must drain it */
            long pend = (long)(mlen - pm + nlen - pn);
            idle((pend + 3) * (F + 1) + 64);
            line_idle("idle: TXI did not send everything in the background");
            n_drain++;
        }
        else if (a < 90) { if (dev->flush() != 0) fail("flush failed"); line_idle("flush returned before the line was idle"); n_fl++; }
        else idle(rnd(2000));
    }
    if (dev->flush() != 0) fail("final flush");
    line_idle("final flush");
    unsigned long long bytes = out_total;

    /* dead transmitter: give up after the long bound, then the short one; recover when the line moves */
    phase = "dead"; checking = 0; frozen = 1;
    uint8_t big[DC_DBGIO_RING + 64]; memset(big, 'x', sizeof big);
    unsigned long long a0 = accesses;
    errno = 0; if (dev->write_buffer(big, (int)sizeof big, 0) != -1 || errno != EIO) fail("dead line: write did not give up");
    unsigned long long a1 = accesses;
    if (dev->write_buffer(big, 10, 0) != -1) fail("dead line: second write did not give up");
    unsigned long long a2 = accesses;
    if (a2 - a1 > 20000 || a1 - a0 < 1000000) fail("dead line: wrong wait bounds");
    frozen = 0;
    if (dev->flush() != 0) fail("recovery flush");
    if (fcount || transmitting || !(sr & 0x40)) fail("recovery: line not idle");
    if (dev->write_buffer(big, 5000, 0) != 5000) fail("recovery write");

    /* exit: dc_dbgio_sync, then synchronous writes */
    phase = "exit"; exit_fn();
    if (fcount || transmitting || !(sr & 0x40)) fail("dc_dbgio_sync: line not idle");
    if (dev->write_buffer(big, 300, 0) != 300) fail("sync-mode write");
    if (fcount || transmitting || !(sr & 0x40)) fail("sync-mode write returned before the line was idle");

    fprintf(stderr, "test: OK seed %u F %d: %lu writes, %lu masked, %lu nested, %lu drains, %lu flushes, %llu bytes, %lu TXI\n",
            seed, F, n_w, n_mw, n_nested, n_drain, n_fl, bytes, n_isr);
    return 0;
}
