/* Two pieces of KOS that every update passes hundreds of times, with the same results: the Holly interrupt dispatcher (asic.c
 * handler_irq9) and the uptime clock (timer.c __dreamcast_get_ticks, ld --wrap). docs/PERF_STUDIES.md "hw-sys3". */
#include <stdint.h>
#include <kos/irq.h>
#include <arch/irq.h>
#include <arch/timer.h>
#include <dc/asic.h>

/* ---------------- Holly interrupts ---------------- */
#define ISTNRM (*(volatile uint32_t *)0xA05F6900u)   /* bit 30: OR of SB_ISTEXT, bit 31: OR of SB_ISTERR (System Architecture, SB_ISTNRM) */
#define ISTEXT (*(volatile uint32_t *)0xA05F6904u)
#define ISTERR (*(volatile uint32_t *)0xA05F6908u)
static void run(const asic_evt_handler_entry_t *e, uint32_t m, uint32_t code) {   /* lowest bit first, as KOS */
    while (m) {
        if (!(m & 0xFFu)) { m >>= 8; e += 8; code += 8; continue; }
        if ((m & 1u) && e->hdl) e->hdl(code, e->data);
        m >>= 1; e++; code++;
    }
}
/* KOS reads and acknowledges the three status registers at every interrupt and tests 32 bits of each one that is not 0. Here the
 * other two are read when SB_ISTNRM says that they hold something, or holds nothing itself: whatever a summary bit might miss is
 * still pending then, so the interrupt comes again at once with nothing in SB_ISTNRM, and all three are read. */
uint32_t dc_holly_err;               /* every SB_ISTERR bit seen since boot, for the hang report: acknowledged here, most without a handler */
uint32_t dc_holly_start;             /* bits that were set before holly_irq was there, so before the first scene: not ours to explain, not in dc_holly_err */
uint32_t dc_ta_err;                  /* its bits TA_ERR (src/pvr/pvr_ta.c) since the last render was due: of the scene in the TA */
void (*dc_holly_end)(void);          /* run once, when the handlers of the interrupt that set it have returned */
uint32_t dc_holly_own;               /* holly_irq is installed: dc_holly_end will be run */
extern void dc_holly_new(uint32_t bits) __attribute__((weak));   /* src/pvr/pvr_ta.c: bits seen for the first time */
static void holly_irq(irq_t src, irq_context_t *ctx, void *data) {
    (void)src; (void)ctx;
    const asic_evt_handler_entry_t (*const tab)[32] = data;
    const uint32_t n = ISTNRM;
    uint32_t m;
    if (n) {
        ISTNRM = n; run(tab[0], n & 0x3FFFFFFFu, 0);
        if (!(n >> 30)) goto end;
    }
    if ((m = ISTEXT) != 0) { ISTEXT = m; run(tab[1], m, 0x100); }
    if ((m = ISTERR) != 0) { ISTERR = m; if (__builtin_expect(m & ~dc_holly_err, 0) && dc_holly_new) dc_holly_new(m & ~dc_holly_err); dc_holly_err |= m; dc_ta_err |= m; run(tab[2], m, 0x200); }
end:;
    void (*const f)(void) = dc_holly_end;
    if (f) { dc_holly_end = 0; f(); }
}

/* ---------------- uptime ---------------- */
#define TCOR2 (*(volatile uint32_t *)0xFFD80020u)
#define TCNT2 (*(volatile uint32_t *)0xFFD80024u)
#define TCR2  (*(volatile uint16_t *)0xFFD80028u)
#define UNF   0x100u
static volatile uint32_t secs;       /* KOS's count of TMU2 underflows (1 a second), which is static there */
static uint32_t reload;              /* 0: not taken over yet */
static irq_cb_t kos_tmu2;
static void tmu2_irq(irq_t src, irq_context_t *ctx, void *data) {
    (void)data;
    secs++;
    kos_tmu2.hdl(src, ctx, kos_tmu2.data);       /* its own count, and clears UNF */
}
timer_val_t __real___dreamcast_get_ticks(void);
/* KOS reads counter and flag twice. Once is enough when the flag is clear and no underflow was counted meanwhile (the count is
 * the same before and after): the counter then belongs to that count. Flag set (an underflow not counted yet: interrupts are
 * masked, or it came just now): KOS's way. */
timer_val_t __wrap___dreamcast_get_ticks(void) {
    const uint32_t r = reload;
    if (r) {
        uint32_t s, c;
        do {
            s = secs; c = TCNT2;
            if (TCR2 & UNF) return __real___dreamcast_get_ticks();
        } while (s != secs);
        return (timer_val_t){ .secs = s, .ticks = r - c };
    }
    return __real___dreamcast_get_ticks();
}

void dc_kosfast_init(void) {
    static const irq_t ext[3] = { EXC_IRQ9, EXC_IRQB, EXC_IRQD };
    const irq_mask_t old = irq_disable();
    /* KOS clears SB_ISTERR in asic_init, so nothing of the console's firmware is left; what is set now came while the PVR was set up */
    if ((dc_holly_start = ISTERR) != 0) ISTERR = dc_holly_start;
    for (int i = 0; i < 3; i++) {
        const irq_cb_t cb = irq_get_handler(ext[i]);
        if (cb.hdl && cb.data) { irq_set_handler(ext[i], holly_irq, cb.data); dc_holly_own = 1; }   /* KOS's handler table is its argument */
    }
    kos_tmu2 = irq_get_handler(EXC_TMU2_TUNI2);
    for (;;) {
        const timer_val_t t = __real___dreamcast_get_ticks();
        if (!kos_tmu2.hdl) break;
        if (TCR2 & UNF) { irq_restore(old); (void)irq_disable(); continue; }   /* counted first, by KOS */
        secs = t.secs; reload = TCOR2;
        irq_set_handler(EXC_TMU2_TUNI2, tmu2_irq, 0);
        break;
    }
    irq_restore(old);
}
