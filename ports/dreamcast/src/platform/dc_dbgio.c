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
 * Here:
 *  - bytes go into a RING; whoever holds the CPU with interrupts masked moves them into the TX FIFO while it has room
 *    (pump), and the SCIF TXI interrupt (TDFE: FIFO at or below its trigger level) keeps pumping in the background,
 *    so a write returns as soon as its bytes are in the ring. The byte stream is unchanged: same bytes, same order,
 *    '\n' -> "\r\n" when xlat, exactly as KOS scif_write_buffer;
 *  - TEND is cleared in the same interrupt-masked step that queues bytes, right after them: their completion sets it
 *    again (>= one frame time later), so TEND = "everything queued so far has left the shift register" and is never
 *    cleared with the transmitter idle (the wedge above);
 *  - flush (dbgio_flush, and the end of every synchronous write) pumps until ring and FIFO are empty and TEND is set;
 *  - writes are synchronous (complete on the line before returning, like KOS) when called with interrupts masked or
 *    from an interrupt (exception dumps, kernel panics: nothing would drain the ring afterwards), before
 *    dc_dbgio_init, and after dc_dbgio_sync(): called by exit (atexit) and by the arch_abort / arch_reboot wrappers
 *    below (-Wl,--wrap), so the last lines before a halt or abort are on the line as before;
 *  - a ring that does not drain (dead transmitter) is waited for with the old bounds: no progress for TMO_LONG polls
 *    drops the rest of that one call (-1, EIO) and never disables the console; later waits are short until the line
 *    moves again.
 * Reads, detection, IRQ-driven receive: KOS's scif device. */
#include <kos.h>
#include <kos/dbgio.h>
#include <arch/irq.h>
#include <string.h>
#include <errno.h>
#include <stdint.h>
#include <stdlib.h>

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
#define DC_DBGIO_RING 8192u          /* power of two; bursts above it wait for the line (as every write did before) */
#endif
#define DC_DBGIO_PRIO 2              /* TXI priority: above thread level (0), below DMAC (3) and the timers (15) */

/* polls without progress: one byte frees a FIFO slot every 87 us at 115200 (~1 ms at 9600); 10^6 polls >= 0.1 s */
#define TMO_LONG  1000000u
#define TMO_SHORT 2000u

static uint8_t ring[DC_DBGIO_RING] __attribute__((aligned(32)));
static volatile uint32_t rd, wr;     /* free-running; both change only with interrupts masked */
static volatile int stalled;         /* the last wait timed out: short waits until the line moves again */
static volatile int async_on;        /* TXI handler installed (dc_dbgio_init) */
static volatile int sync_mode;       /* dc_dbgio_sync(): every write completes on the line */

/* interrupts masked: ring -> TX FIFO while it has room */
static void pump(void) {
    uint32_t r = rd, w = wr;
    if (r == w) return;
    for (uint32_t room = 16u - TXCOUNT(); room && r != w; room--) TX_PUT(ring[r++ % DC_DBGIO_RING]);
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

static int dc_scif_flush(void) {
    uint32_t idle = 0, tmo = stalled ? TMO_SHORT : TMO_LONG, last_rd = rd, last_cnt = 99;
    for (;;) {
        irq_mask_t old = irq_disable();
        pump();
        uint32_t cnt = TXCOUNT(), r = rd;
        int done = r == wr && !cnt && (SR_GET() & TEND);
        irq_restore(old);
        if (done) return 0;
        if (r != last_rd || cnt != last_cnt) { idle = 0; last_rd = r; last_cnt = cnt; stalled = 0; }
        else if (++idle >= tmo) { stalled = 1; errno = EIO; return -1; }
    }
}

static int dc_scif_write_buffer(const uint8_t *data, int len, int xlat) {
    irq_mask_t probe = irq_disable();
    int sync = sync_mode || !async_on || (probe & 0xF0u) || irq_inside_int();
    irq_restore(probe);
    uint32_t idle = 0, tmo = stalled ? TMO_SHORT : TMO_LONG, last_rd = rd;
    int n = 0, cr = 0;   /* cr: the '\r' of the current '\n' is already in the ring */
    while (len > 0) {
        irq_mask_t old = irq_disable();
        pump();
        uint32_t w = wr, room = DC_DBGIO_RING - (w - rd), put = 0;
        for (; len > 0 && room; room--, put++) {
            uint8_t c = *data;
            if (xlat && c == '\n' && !cr) { ring[w++ % DC_DBGIO_RING] = '\r'; cr = 1; continue; }
            ring[w++ % DC_DBGIO_RING] = c; data++; len--; cr = 0;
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
    if (sync && dc_scif_flush() < 0) return -1;
    return n;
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

/* Everything written so far onto the line; later writes synchronous. Before anything that stops the CPU from taking
 * interrupts for good (halt, abort, reboot, exit). */
void dc_dbgio_sync(void) {
    sync_mode = 1;
    if (rd != wr || async_on) dc_scif_flush();
}

#ifndef DC_DBGIO_HOST
/* -Wl,--wrap=arch_abort,--wrap=arch_reboot (Makefile): abort(), assert, kernel panics and the port's abort override
 * end in arch_abort, which masks interrupts before it returns to the loader. Weak: links without the wraps too
 * (the wrappers are then never called, and queued text before an abort can be lost). */
void __real_arch_abort(void) __attribute__((noreturn, weak));
void __real_arch_reboot(void) __attribute__((noreturn, weak));
void __wrap_arch_abort(void) { dc_dbgio_sync(); __real_arch_abort(); }
void __wrap_arch_reboot(void) { dc_dbgio_sync(); __real_arch_reboot(); }
#endif

/* Replace the console device when it is KOS's scif (dcload / framebuffer consoles are left alone). Call first in
 * main (the device switch is not synchronised with other writers). Returns 1 if switched. */
int dc_dbgio_init(void) {
    const char *cur = dbgio_dev_get();
    if (!cur || strcmp(cur, "scif")) return 0;
    dbgio_add_handler(&dc_dbgio_scif);
    if (dbgio_dev_select("dc_scif") != 0) return 0;
    irq_mask_t old = irq_disable();
    SCR_SET(SCR_GET() & (uint16_t)~TIE);
    irq_set_handler(EXC_SCIF_TXI, txi_irq, NULL);
    if (irq_get_priority(IRQ_SRC_SCIF) == IRQ_PRIO_MASKED) irq_set_priority(IRQ_SRC_SCIF, DC_DBGIO_PRIO);
    async_on = 1;
    irq_restore(old);
    atexit(dc_dbgio_sync);   /* runs after the atexit handlers registered later (LIFO) */
    return 1;
}
