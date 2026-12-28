/* Port console writer: the KOS "scif" dbgio device with a race-free flush and interrupt-driven transmit
 * (dbgio device "dc_scif").
 *
 * Why (1), the wedge: KOS scif_flush() clears TEND (SCFSR2 bit 6) and then waits for it. TEND is set only when the
 * transmitter finishes its last byte with the FIFO empty (SH7750 SCIF; flycast core/hw/sh4/modules/serial.cpp
 * txDone). If the writer is preempted after its last byte for longer than the FIFO takes to drain, TEND is set during
 * the preemption and the flush then clears it with the transmitter idle: it is never set again, the wait times out and
 * KOS sets serial_enabled = 0 for the rest of the run (docs/SH4_PERF.md "Serial wedge").
 * Why (2), the cost: KOS's writer polls the 16-byte TX FIFO and flushes after every buffer, so every printf costs its
 * full transmit time on the calling thread (87 us per byte at 115200): scif_write was the top non-PVR SH-4 function in
 * the b21 AUTO_LOAD profile (3.3 ms/frame, ~40 KB of console text in 31 s; docs/SH4_PERF.md "dbgio async").
 *
 * Why (3), never wait (i14): with 8 KiB a burst of census lines filled the ring and the writer busy-polled the line:
 * dc_scif_write_buffer was 21% of all g55 DR samples (6.7 ms/frame, up to 65% of a loading window; HL/anon census
 * ~110 KB per 10 s at 11.5 KB/s).
 *
 * Here:
 *  - bytes go into a RING (DC_DBGIO_RING, 64 KiB from the KOS heap at dc_dbgio_init; the 8 KiB static ring if that
 *    allocation fails, with a note); whoever holds the CPU with interrupts masked moves them into the TX FIFO while it
 *    has room (pump), and the SCIF TXI interrupt (TDFE: FIFO at or below its trigger level) keeps pumping in the
 *    background. The byte stream is unchanged: same bytes, same order, '\n' -> "\r\n" when xlat, exactly as KOS
 *    scif_write_buffer;
 *  - a write never waits, from any context: it is queued whole in one interrupt-masked step, or, if the ring has no
 *    room for all of it, dropped whole and counted (no partial lines). The next thread-context write (or flush) with
 *    room first queues "\r\nserial: dropped <bytes> bytes in <writes> writes\r\n". Nothing dropped: output identical;
 *  - TEND is cleared in the same interrupt-masked step that queues bytes, right after them: their completion sets it
 *    again (>= one frame time later), so TEND = "everything queued so far has left the shift register" and is never
 *    cleared with the transmitter idle (the wedge above);
 *  - flush (dbgio_flush) pumps until ring and FIFO are empty and TEND is set (bounded as below);
 *  - writes are synchronous (wait for room, complete on the line before returning, like KOS) only before
 *    dc_dbgio_init and after dc_dbgio_sync(): called by exit (atexit), dc_halt (main.c) and the arch_abort /
 *    arch_reboot wrappers below (-Wl,--wrap; abort, assert, kernel panics after an exception dump), so text queued
 *    before a halt or abort reaches the line. Not covered: a hang with interrupts masked for good right after a
 *    print (its text stays queued);
 *  - a line that does not drain (dead transmitter) is waited for with the old bounds: no progress for TMO_LONG polls
 *    gives up (-1, EIO) and never disables the console; later waits are short until the line moves again.
 * Reads, detection, IRQ-driven receive: KOS's scif device. */
#include "platform/dc_crumb.h"
#include <kos.h>
#include <kos/dbgio.h>
#include <arch/irq.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <errno.h>
#include <stdint.h>
#include <stdlib.h>
#include <malloc.h>
#include <limits.h>

#ifndef DC_DBGIO_HOST   /* host test (tests/asm_c/test_dbgio.c) supplies a model of these */
#define SCSCR2  (*(volatile uint16_t *)0xFFE80008u)
#define SCFTDR2 (*(volatile uint8_t  *)0xFFE8000Cu)
#define SCFSR2  (*(volatile uint16_t *)0xFFE80010u)
#define SCFDR2  (*(volatile uint16_t *)0xFFE8001Cu)
#define TX_PUT(c)  (SCFTDR2 = (c))
#define SR_GET()   (SCFSR2)
#define SR_SET(v)  (SCFSR2 = (v))
#define SCR_GET()  (SCSCR2)
#define SCR_SET(v) (SCSCR2 = (v))
#define TXCOUNT()  ((SCFDR2 >> 8) & 0x1Fu)
#endif
#define TEND 0x40u
#define TDFE 0x20u
#define TIE  0x80u

#ifndef DC_DBGIO_RING
#ifdef DC_NOSTATS
#define DC_DBGIO_RING 4096u          /* game disc: no census lines, a small static ring only: resident memory is the game's pages */
#endif
#endif
#ifndef DC_DBGIO_RING
#define DC_DBGIO_RING 65536u         /* power of two, KOS heap: g55 DR census peak ~110 KB / 10 s, PROF window <= 100 KB */
#endif
#define RING0 (DC_DBGIO_RING < 8192u ? DC_DBGIO_RING : 8192u)   /* static: before init, and if the heap has no room */
#define DC_DBGIO_PRIO 2              /* TXI priority: above thread level (0), below DMAC (3) and the timers (15) */

/* polls without progress: one byte frees a FIFO slot every 87 us at 115200 (~1 ms at 9600); 10^6 polls >= 0.1 s */
#define TMO_LONG  1000000u
#define TMO_SHORT 2000u

static uint8_t ring0[RING0] __attribute__((aligned(32)));
static uint8_t *ring = ring0;
static uint32_t rsize = RING0;       /* power of two */
static volatile uint32_t rd, wr;     /* free-running; both change only with interrupts masked */
static volatile uint32_t drop_b, drop_w, rep_b, rep_w;   /* dropped bytes / writes so far; the part already reported */
static volatile int stalled;         /* the last wait timed out: short waits until the line moves again */
static volatile int async_on;        /* TXI handler installed (dc_dbgio_init) */
static volatile int sync_mode;       /* dc_dbgio_sync(): every write completes on the line */

/* interrupts masked: ring -> TX FIFO while it has room */
static void pump(void) {
    uint32_t r = rd, w = wr;
    if (r == w) return;
    for (uint32_t room = 16u - TXCOUNT(); room && r != w; room--) TX_PUT(ring[r++ & (rsize - 1u)]);
    rd = r;
    SR_SET(SR_GET() & (uint16_t)~TEND);   /* these bytes are pending: their completion sets TEND again */
}

/* SCIF TXI (TDFE with TIE): refill; TIE off when the ring is empty, else TDFE cleared (the FIFO is full here, above
 * the trigger level, so the clear takes; TDFE is set again when the FIFO drains to the trigger) */
static void txi_irq(irq_t src, irq_context_t *cx, void *d) {
    (void)src; (void)cx; (void)d;
    pump();
    if (rd == wr) SCR_SET(SCR_GET() & (uint16_t)~TIE);
    else SR_SET(SR_GET() & (uint16_t)~TDFE);
}

static int report(void);
static int dc_scif_flush(void) {
    uint32_t idle = 0, tmo = stalled ? TMO_SHORT : TMO_LONG, last_rd = rd, last_cnt = 99;
    for (;;) {
        irq_mask_t old = irq_disable();
        pump();
        if (!irq_inside_int() && rep_w != drop_w && report()) pump();   /* a pending drop report goes out first */
        uint32_t cnt = TXCOUNT(), r = rd;
        int done = r == wr && !cnt && (SR_GET() & TEND);   /* a pending report was queued above if it fit */
        irq_restore(old);
        if (done) return 0;
        if (r != last_rd || cnt != last_cnt) { idle = 0; last_rd = r; last_cnt = cnt; stalled = 0; }
        else if (++idle >= tmo) { stalled = 1; errno = EIO; return -1; }
    }
}

/* interrupts masked: queue the drop report if anything is unreported and it fits; returns 0 if it does not fit */
static int report(void) {
    uint32_t nb = drop_b, nw = drop_w;
    if (nw == rep_w) return 1;
    char m[80], d[2][12]; uint32_t v[2] = { nb - rep_b, nw - rep_w }, l = 0;
    for (int k = 0; k < 2; k++) {   /* decimal, no libc (any context) */
        char t[12]; int i = 0; uint32_t x = v[k];
        do { t[i++] = (char)('0' + x % 10u); x /= 10u; } while (x);
        int j = 0; while (i) d[k][j++] = t[--i]; d[k][j] = 0;
    }
    static const char *const part[] = { "\r\nserial: dropped ", 0, " bytes in ", 0, " writes\r\n" };
    for (int k = 0; k < 5; k++) for (const char *p = part[k] ? part[k] : d[k >> 1]; *p; p++) m[l++] = *p;
    uint32_t w = wr;
    if (rsize - (w - rd) < l) return 0;
    for (uint32_t i = 0; i < l; i++) ring[w++ & (rsize - 1u)] = (uint8_t)m[i];
    wr = w; rep_b = nb; rep_w = nw;
    return 1;
}

/* before init / after dc_dbgio_sync: wait for room and for the line, as KOS (bounded) */
static int write_sync(const uint8_t *data, int len, int xlat) {
    uint32_t idle = 0, tmo = stalled ? TMO_SHORT : TMO_LONG, last_rd = rd;
    int n = 0, cr = 0;   /* cr: the '\r' of the current '\n' is already in the ring */
    while (len > 0) {
        irq_mask_t old = irq_disable();
        pump();
        if (!irq_inside_int()) report();
        uint32_t w = wr, room = rsize - (w - rd), put = 0;
        for (; len > 0 && room; room--, put++) {
            uint8_t c = *data;
            if (xlat && c == '\n' && !cr) { ring[w++ & (rsize - 1u)] = '\r'; cr = 1; continue; }
            ring[w++ & (rsize - 1u)] = c; data++; len--; cr = 0;
        }
        wr = w;
        pump();
        if (async_on && rd != wr) SCR_SET(SCR_GET() | TIE);
        uint32_t r = rd;
        irq_restore(old);
        n += (int)put;
        if (put || r != last_rd) { idle = 0; last_rd = r; stalled = 0; }
        else if (++idle >= tmo) { stalled = 1; errno = EIO; return -1; }
    }
    if (dc_scif_flush() < 0) return -1;
    return n;
}

static int dc_scif_write_buffer(const uint8_t *data, int len, int xlat) {
    if (sync_mode || !async_on) return write_sync(data, len, xlat);
    if (len <= 0) return 0;
    uint32_t need = (uint32_t)len;   /* bytes in the ring: + one '\r' per '\n' when xlat */
    if (xlat) for (int i = 0; i < len; i++) need += data[i] == '\n';
    irq_mask_t old = irq_disable();
    pump();
    int ok = irq_inside_int() || report();   /* the report first (thread context only: one writer at a time) */
    uint32_t w = wr;
    if (ok && need <= rsize - (w - rd)) {
        if (need == (uint32_t)len) {
            uint32_t o = w & (rsize - 1u), a = rsize - o < need ? rsize - o : need;
            memcpy(ring + o, data, a); memcpy(ring, data + a, need - a);
            w += need;
        } else for (int i = 0; i < len; i++) {
            if (data[i] == '\n') ring[w++ & (rsize - 1u)] = '\r';
            ring[w++ & (rsize - 1u)] = data[i];
        }
        wr = w;
        pump();
    } else { drop_b += need; drop_w++; }
    if (rd != wr) SCR_SET(SCR_GET() | TIE);
    irq_restore(old);
    return (int)need;
}

extern dbgio_handler_t dbgio_scif;
static int dc_scif_detected(void) { return dbgio_scif.detected(); }
static int dc_scif_init(void) { if (rd != wr) dc_scif_flush(); return dbgio_scif.init(); }
static int dc_scif_shutdown(void) { if (rd != wr) dc_scif_flush(); return dbgio_scif.shutdown(); }
static int dc_scif_set_irq_usage(int mode) {
    int r = dbgio_scif.set_irq_usage(mode);   /* KOS masks the whole SCIF source when receive IRQs are turned off */
    if (async_on && irq_get_priority(IRQ_SRC_SCIF) == IRQ_PRIO_MASKED) irq_set_priority(IRQ_SRC_SCIF, DC_DBGIO_PRIO);
    return r;
}
static int dc_scif_read_buffer(uint8_t *data, int len) { return dbgio_scif.read_buffer(data, len); }

static dbgio_handler_t dc_dbgio_scif = {
    .name = "dc_scif",
    .detected = dc_scif_detected,
    .init = dc_scif_init,
    .shutdown = dc_scif_shutdown,
    .set_irq_usage = dc_scif_set_irq_usage,
    .flush = dc_scif_flush,
    .write_buffer = dc_scif_write_buffer,
    .read_buffer = dc_scif_read_buffer,
};

/* Free bytes in the ring (a write of up to this many bytes, after xlat, is not dropped); INT_MAX while writes are
 * synchronous (they wait). For a writer that would rather sleep than lose output (dc_prof's dump). */
int dc_dbgio_room(void) {
    if (sync_mode || !async_on) return INT_MAX;
    return (int)(rsize - (wr - rd));
}

/* Everything written so far onto the line; later writes synchronous. Before anything that stops the CPU from taking
 * interrupts for good (halt, abort, reboot, exit). */
void dc_dbgio_sync(void) {
    sync_mode = 1;
    if (rd != wr || async_on) dc_scif_flush();
}

#ifndef DC_DBGIO_HOST
#include "platform/dc_hwwatch.h"
#include <dc/fs_dcload.h>
int dc_dbgio_tail(uint32_t back) { return back && back <= wr && back <= rsize ? ring[(wr - back) & (rsize - 1u)] : -1; }
/* -Wl,--wrap=arch_abort,--wrap=arch_reboot (Makefile): abort(), assert, kernel panics and the port's abort override
 * end in arch_abort, which masks interrupts before it returns to the loader. Weak: links without the wraps too
 * (the wrappers are then never called, and queued text before an abort can be lost). */
void __real_arch_abort(void) __attribute__((noreturn, weak));
void __real_arch_reboot(void) __attribute__((noreturn, weak));
/* Without dcload there is no loader to return to: KOS's arch_abort would reset the PVR (black screen) and re-enter the
 * program. Paint the reason and stop here instead. */
void __wrap_arch_abort(void) {
    uint32_t ra = (uint32_t)(uintptr_t)__builtin_return_address(0);
    DC_CRUMB(CR_ABORT, 0xAB0, ra);
    if (dc_hw_fatal && dcload_type == DCLOAD_TYPE_NONE) {
        dc_hw_fatal("abort from", ra);          /* leaves IRQs masked */
        dbgio_write_str("UNLEASHED-DC: exit -> halted (abort)\n");
        dc_dbgio_sync();
        for (;;) __asm__ volatile("sleep");
    }
    dc_dbgio_sync(); __real_arch_abort();
}
void __wrap_arch_reboot(void) { DC_CRUMB(CR_ABORT, 0xEB0, (uint32_t)(uintptr_t)__builtin_return_address(0)); dc_dbgio_sync(); __real_arch_reboot(); }
/* -Wl,--wrap=printf,--wrap=puts (Makefile; KOS's dbglog is printf): text from an exception or interrupt handler, or from a thread
 * with interrupts masked, goes straight to the console writer above, which never waits. newlib's stdout has a spin lock: a handler
 * that finds another thread in it spins for ever (KOS thd_pass returns at once in an interrupt), and a thread with interrupts masked
 * gives the CPU away in the middle of the change it masks them for. The memory pager reports a full pool from the TLB-miss exception
 * (dc_vmem.c zr_reclaim_, zr_squeeze), KOS a refused rumble command from the Maple interrupt. A line of more than 511 bytes is cut. */
static int no_wait(void) {
    uint32_t sr;
    __asm__ volatile("stc sr,%0" : "=r"(sr));
    return irq_inside_int() || (sr & 0xF0u);
}
/* The disc reader never waits for stdout: a thread that faults inside printf (a string on a page that is not there) holds the lock while
 * the pager waits for this reader. */
extern int dc_disc_on_reader(void) __attribute__((weak));
static inline int on_reader(void) { return dc_disc_on_reader && dc_disc_on_reader(); }
/* A thread's text: vsnprintf, then one fwrite. vprintf / fprintf would keep newlib's second formatter resident (_vfprintf_r, 12.6 KB) for the same
 * bytes, and format with stdout's lock held. A line of 256 bytes or more: from the heap, cut at 255 if there is no room */
static __attribute__((noinline)) int put_text(const char *fmt, va_list ap) {
    char b[256], *p = b;
    va_list a2;
    va_copy(a2, ap);
    int n = vsnprintf(b, sizeof b, fmt, ap);
    if (n >= (int)sizeof b) {
        p = malloc((size_t)n + 1u);
        if (p) n = vsnprintf(p, (size_t)n + 1u, fmt, a2);
        else { p = b; n = (int)sizeof b - 1; b[n - 1] = '\n'; }
    }
    va_end(a2);
    if (n > 0) fwrite(p, 1, (size_t)n, stdout);
    if (p != b) free(p);
    return n;
}
static int put_line(const char *fmt, ...) { va_list ap; va_start(ap, fmt); const int n = put_text(fmt, ap); va_end(ap); return n; }
int __wrap_printf(const char *fmt, ...) {
    static char line[512];   /* not on the 4 KiB exception stack; one user at a time: interrupts are masked here */
    va_list ap;
    int n;
    va_start(ap, fmt);
    if (no_wait()) {
        n = vsnprintf(line, sizeof line, fmt, ap);
        if (n >= (int)sizeof line) line[sizeof line - 2] = '\n';
        if (n > 0) dbgio_write_str(line);
    } else if (on_reader()) {
        static char rline[512];
        n = vsnprintf(rline, sizeof rline, fmt, ap);
        if (n >= (int)sizeof rline) rline[sizeof rline - 2] = '\n';
        if (n > 0) dbgio_write_str(rline);
    } else n = put_text(fmt, ap);
    va_end(ap);
    return n;
}
int __wrap_puts(const char *s) {
    if (!no_wait() && !on_reader()) return put_line("%s\n", s);   /* not __real_puts: with every puts wrapped nothing takes the real one out of libc.a */
    dbgio_write_str(s); dbgio_write_str("\n");
    return 1;
}
#endif

/* Replace the console device when it is KOS's scif (dcload / framebuffer consoles are left alone). Call first in
 * main (the device switch is not synchronised with other writers). Returns 1 if switched. */
int dc_dbgio_init(void) {
    const char *cur = dbgio_dev_get();
    if (!cur || strcmp(cur, "scif")) return 0;
    /* the ring is empty and used by no one yet (the device is not selected) */
    uint8_t *big = DC_DBGIO_RING > RING0 ? memalign(32, DC_DBGIO_RING) : NULL;
    if (big) { ring = big; rsize = DC_DBGIO_RING; }
    dbgio_add_handler(&dc_dbgio_scif);
    if (dbgio_dev_select("dc_scif") != 0) { if (big) { ring = ring0; rsize = RING0; free(big); } return 0; }
    irq_mask_t old = irq_disable();
    SCR_SET(SCR_GET() & (uint16_t)~TIE);
    irq_set_handler(EXC_SCIF_TXI, txi_irq, NULL);
    if (irq_get_priority(IRQ_SRC_SCIF) == IRQ_PRIO_MASKED) irq_set_priority(IRQ_SRC_SCIF, DC_DBGIO_PRIO);
    async_on = 1;
    irq_restore(old);
    atexit(dc_dbgio_sync);   /* runs after the atexit handlers registered later (LIFO) */
    if (rsize < DC_DBGIO_RING)
        printf("dbgio: no heap for the %u KiB console ring, using %u KiB (writes that do not fit are dropped)\n",
               (unsigned)(DC_DBGIO_RING >> 10), (unsigned)(RING0 >> 10));
    return 1;
}
