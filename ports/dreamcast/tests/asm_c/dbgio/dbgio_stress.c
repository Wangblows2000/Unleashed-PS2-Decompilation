/* Console-wedge test for src/platform/dc_dbgio.c (tests/asm_c/dbgio/run.sh builds it twice: with the port's dc_scif
 * device, -DUSE_DC_DBGIO, and with KOS's scif device as the control, which must wedge).
 *  1. stress: the profiler's dump rate (SCBRR2 = 0, switched with the transmitter idle as src/prof/dc_prof.c does),
 *     two writer threads printing numbered lines (printf: newlib stdio -> fs_pty -> dbgio, the game's path), and a
 *     TMU1 interrupt every 140-340 us (pseudo-random) that busy-waits 70-130 us, longer than the TX FIFO takes to
 *     drain at this rate: preemption at every point of the write/flush path,
 *     including between a line's last byte and its flush (the KOS race: the flush then clears TEND with the
 *     transmitter idle and KOS disables serial for good).
 *  2. idle flush: dbgio_flush() with the transmitter idle (TX FIFO empty, TEND set), the race's end state made
 *     deterministic; then a line must still come out.
 * The host side (check.py) requires every line of both threads, in order, undamaged, and the final marker. */
#include <kos.h>
#include <kos/dbgio.h>
#include <arch/irq.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#ifdef USE_DC_DBGIO
int dc_dbgio_init(void);
#define NTAIL 400   /* abort-tail lines (16 bytes each with \r) */
#define HANDLER "dc_scif"
#else
#define HANDLER "scif"
#endif

#define SCBRR2  (*(volatile uint8_t  *)0xFFE80004u)
#define SCSCR2  (*(volatile uint16_t *)0xFFE80008u)
#define SCFSR2  (*(volatile uint16_t *)0xFFE80010u)
#define SCFDR2  (*(volatile uint16_t *)0xFFE8001Cu)
#define TMU_TSTR  (*(volatile uint8_t  *)0xFFD80004u)
#define TMU_TCOR1 (*(volatile uint32_t *)0xFFD80014u)
#define TMU_TCNT1 (*(volatile uint32_t *)0xFFD80018u)
#define TMU_TCR1  (*(volatile uint16_t *)0xFFD8001Cu)
#define TCR_UNF   0x0100u
#define TCR_UNIE  0x0020u
#define TMU_PCK   (199499520u / 4u)
#define TICK_HZ   (TMU_PCK / 4u)          /* TPSC 0: Pck/4 = 12.47 MHz */

#define NLINES 6000                       /* per thread */

static void scif_rate(uint8_t brr) {       /* as src/prof/dc_prof.c */
    for (int t = 0; t < 4000000; t++) {
        irq_mask_t old = irq_disable();
        if ((!((SCFDR2 >> 8) & 0x1F) && (SCFSR2 & 0x40)) || t == 3999999) {
            uint16_t scr = SCSCR2;
            SCSCR2 = scr & ~0x30u;
            SCBRR2 = brr;
            for (volatile int d = 0; d < 2000; d++) {}
            SCSCR2 = scr;
            irq_restore(old);
            return;
        }
        irq_restore(old);
    }
}

static volatile uint32_t n_irq, rng = 12345;
#define US(n) (TICK_HZ / 1000000u * (n))
static void isr(irq_t src, irq_context_t *cx, void *d) {
    (void)src; (void)cx; (void)d;
    TMU_TCR1 = TCR_UNIE;                                        /* clear UNF */
    uint32_t top = TMU_TCOR1;
    rng = rng * 1103515245u + 12345u;
    uint32_t busy = US(70) + (rng >> 8) % US(60);               /* 70..130 us: longer than a FIFO drain */
    while (top - TMU_TCNT1 < busy) {}                           /* counts down from top (busy < top: no reload) */
    TMU_TCOR1 = US(140) + (rng >> 16) % US(200);                /* next period 140..340 us: no phase lock */
    n_irq++;
}
static void tmu1(int on) {
    irq_mask_t old = irq_disable();
    TMU_TSTR = TMU_TSTR & ~2u;
    if (on) {
        irq_set_handler(EXC_TMU1_TUNI1, isr, NULL);
        TMU_TCOR1 = TMU_TCNT1 = US(143);
        TMU_TCR1 = TCR_UNIE;
        irq_set_priority(IRQ_SRC_TMU1, 15);
        TMU_TSTR = TMU_TSTR | 2u;
    } else {
        TMU_TCR1 = 0;
        irq_set_priority(IRQ_SRC_TMU1, 0);
        irq_set_handler(EXC_TMU1_TUNI1, NULL, NULL);
    }
    irq_restore(old);
}

static void *writer(void *p) {
    char id = (char)(uintptr_t)p;
    for (int i = 0; i < NLINES; i++) {
        uint32_t ck = (uint32_t)i * 2654435761u ^ (uint32_t)id;
        printf("%c %05d %08lx\n", id, i, (unsigned long)ck);   /* newlib stdio -> fs_pty -> dbgio, as the game */
    }
    return NULL;
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
#ifdef USE_DC_DBGIO
    int sw = dc_dbgio_init();
#else
    int sw = 0;
#endif
    dbgio_printf("DBGIO start handler=%s switched=%d dev=%s\n", HANDLER, sw, dbgio_dev_get());
    uint8_t brr = SCBRR2;
    scif_rate(0);
    tmu1(1);
    kthread_t *a = thd_create(0, writer, (void *)'A'), *b = thd_create(0, writer, (void *)'B');
    thd_join(a, NULL); thd_join(b, NULL);
    fflush(stdout);
    tmu1(0);
#ifdef USE_DC_DBGIO
    dbgio_flush();   /* dc_scif queues: onto the line at the fast rate before switching back (as dc_prof.c) */
#endif
    scif_rate(brr);
    dbgio_printf("DBGIO stress done irqs=%lu\n", (unsigned long)n_irq);
    /* idle flush: transmitter idle, then a flush (KOS: clears TEND, waits for it in vain, disables serial) */
    for (int t = 0; t < 4000000 && (((SCFDR2 >> 8) & 0x1F) || !(SCFSR2 & 0x40)); t++) {}
    int r = dbgio_flush();
    dbgio_printf("DBGIO idle flush returned %d\n", r);
    dbgio_printf("DBGIO TEST DONE\n");
#ifdef USE_DC_DBGIO
    /* abort tail: ~6 KB queued (interrupt-driven console), then abort(), which masks interrupts and leaves: the
     * arch_abort wrapper (-Wl,--wrap=arch_abort) must put all of it on the line first */
    for (int k = 0; k < NTAIL; k++) dbgio_printf("T %04d %08lx\n", k, (unsigned long)((k * 2654435761u) ^ 0x5Au));
    dbgio_printf("DBGIO TAIL END\n");
    abort();
#endif
    for (;;) thd_sleep(1000);   /* keep the emulator's fields running until the harness ends the run */
}
