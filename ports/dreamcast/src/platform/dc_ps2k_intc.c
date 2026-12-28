/* PS2 EE kernel: interrupt (INTC/DMAC/SBUS) handlers, alarms, CPU timer, GS IMR, vsync flag, exception vectors.
 *  All handlers and alarm/timer callbacks run in ONE top-priority KOS dispatcher thread (translated code needs a
 *  normal stack, never a KOS IRQ), so they are serialised like EE interrupt handlers. Sources set pending bits
 *  (I_STAT/D_STAT style, coalescing) from any context; a pending bit is delivered when its cause is enabled.
 *  VBLANK_START (2) and VBLANK_END (3) both fire at the DC vblank.
 *  Syscall numbers/contracts follow ps2sdk ee/kernel (syscallnr.h, kernel.S); negative numbers = "i" variants. */
#include "dc_ps2k.h"
#include "dc_stackguard.h"   /* dc_thd_create: guarded intc stack */
#include "dc_hwwatch.h"     /* DC_HW_NAME: hang report */
#include "../mem/dc_vmem.h"   /* dc_vm_tcg_self: page-in fills in handlers save / restore the translated-call globals */
#include <kos.h>
#include <kos/thread.h>
#include <kos/sem.h>
#include <arch/cache.h>
#include <arch/timer.h>
#include <dc/vblank.h>
#include <stdio.h>
#include <string.h>

uint32_t ps2_cop0_count(void);                 /* dc_ps2kernel.c: 294.912 MHz */
uint32_t dc_hw_r32(uint32_t a);                /* dc_ps2hw.c register shadow */
void dc_hw_w32(uint32_t a, uint64_t v);

#define GS_CSR   0x12001000u
#define GS_IMR   0x12001010u
#define D_STAT   0x1000E010u
#define MAX_HND  64
#define MAX_ALARM 64
#define NS_PER_S 1000000000ull

/* Hooks other modules may set. Interrupt2Iop has no IOP to interrupt on DC: the IOP model (dc_ps2iop.c) can
 * install this to react; unset -> logged once and ignored. */
void (*dc_ps2k_interrupt2iop_hook)(int cause);

/* ---------------- state ---------------- */
struct hnd { int used, cause, enabled, next; uint32_t addr, arg; void *fn; };   /* next: pool index+1, 0 = end */
static struct hnd intc_h[MAX_HND], dmac_h[MAX_HND];
static int intc_head[16], dmac_head[16];       /* first handler (index+1) per cause/channel */
static volatile uint32_t intc_on;              /* INTC_MASK: bit = cause enabled */
static volatile uint32_t intc_stat;            /* pending INTC causes (I_STAT) */
static volatile uint32_t dmac_pend;            /* pending DMAC channels */
static volatile uint32_t sbus_pend;            /* pending SBUS causes */
static uint32_t sbus_fn[32];
static uint32_t vsync_flag_ptr, vsync_csr_ptr;
static uint32_t vtlb_h[4], vcommon_h[16], vint_h[16];
static uint32_t cpu_timer_handler;
static uint64_t cpu_deadline_ns;               /* 0 = disarmed */
static struct { int used; uint16_t ticks; uint64_t deadline_ns; uint32_t addr, arg; } alarm_t[MAX_ALARM];
/* One past the highest alarm slot ever used (SetAlarm takes the lowest free slot: 1-2 with the CRI server's alarm).
 * The dispatcher's scans stop there: slots at or above it were never used, so every scan's result is unchanged. They ran
 * over all 64 slots three times per wake (fire_timers twice, each slot under its own IRQ mask pair, and
 * next_deadline), ~500-1000 wakes a second with the CRI alarm. Grows with IRQs masked, before the SetAlarm kick. */
static volatile int alarm_hi;

static semaphore_t intc_wake;
kthread_t *dc_ps2k_intc_thr;   /* also dc_maskwatch.c */
static volatile uint32_t vblank_count;
static void intc_init(void);

static uint64_t now_ns(void) { return timer_ns_gettime64(); }
/* Wake the dispatcher. From interrupt context (KOS vblank IRQ; raise / DMAC-complete hooks called from IRQ callbacks)
 * the switch happens at that interrupt's exit, as the EE enters its handler at the interrupt: sem_signal alone only
 * queues the dispatcher, and the interrupted thread kept the CPU until the next 10 ms KOS tick or its next block (up
 * to 10 ms late every vblank for VSync semaphores, CRI server wakes, alarms re-armed from the handlers; KOS idle never
 * yields). thd_schedule(true) re-queues the interrupted thread at the head of its level, as dc_dma.c irq_done does.
 * Thread context: unchanged (the dispatcher runs when the caller blocks or at the tick). */
static void intc_kick(void) {
    int waiting = intc_wake.count < 0;   /* the dispatcher is blocked on it (sem_wait / sem_wait_timed) */
    sem_signal(&intc_wake);
    if (waiting && irq_inside_int()) thd_schedule(true);
}
#include "dc_ps2k_time.h"   /* the conversions below without 64-bit division */
#include "dc_irqbar.h"   /* last: irq_disable with a barrier here */
static uint64_t hsync_ticks_to_ns(uint32_t t) { return dc_hsync_ticks_ns(t); }   /* NTSC HSYNC 15.734264 kHz; t = u16 */

static void *resolve(struct hnd *h) {
    if (!h->fn) h->fn = mips_resolve(h->addr);
    return h->fn;
}

/* Insert before `next` (handler id, same cause) or append when next==0/invalid. Returns id or -1. */
/* An asynchronous callback argument that points into SH-4 RAM outside the PS2 window is a native stack/heap address
 * (translated frames live on KOS thread stacks): the callback would write through it after the frame may be gone. */
static void async_arg_check(const char *what, uint32_t fn, uint32_t arg) {
    if (arg >= 0x8C000000u && arg < 0x8E000000u)
        printf("ps2k: %s callback %08lx with native-memory arg %08lx (stack object?)\n", what, (unsigned long)fn, (unsigned long)arg);
}
static int hnd_add(struct hnd *pool, int *head, int cause, uint32_t addr, int next, uint32_t arg) {
    if (!irq_inside_int()) async_arg_check("handler", addr, arg);
    irq_mask_t m = irq_disable();
    int slot = -1;
    for (int i = 0; i < MAX_HND; i++) if (!pool[i].used) { slot = i; break; }
    if (slot < 0) { irq_restore(m); return -1; }
    struct hnd *h = &pool[slot];
    h->used = 1; h->cause = cause; h->enabled = 1; h->addr = addr; h->arg = arg; h->fn = 0; h->next = 0;
    if (next >= 1 && next <= MAX_HND && pool[next - 1].used && pool[next - 1].cause == cause) {
        if (head[cause] == next) { h->next = next; head[cause] = slot + 1; }
        else {
            int p = head[cause];
            while (p && pool[p - 1].next != next) p = pool[p - 1].next;
            if (p) { h->next = next; pool[p - 1].next = slot + 1; } else next = 0;
        }
    } else next = 0;
    if (!next) {
        if (!head[cause]) head[cause] = slot + 1;
        else { int p = head[cause]; while (pool[p - 1].next) p = pool[p - 1].next; pool[p - 1].next = slot + 1; }
    }
    irq_restore(m);
    resolve(h);
    return slot + 1;
}
/* Unlink; the removed node keeps its `next` so an in-flight walk by the dispatcher can continue. */
static int hnd_remove(struct hnd *pool, int *head, int cause, int id) {
    if (id < 1 || id > MAX_HND) return -1;
    irq_mask_t m = irq_disable();
    struct hnd *h = &pool[id - 1];
    if (!h->used || h->cause != cause) { irq_restore(m); return -1; }
    if (head[cause] == id) head[cause] = h->next;
    else { int p = head[cause]; while (p && pool[p - 1].next != id) p = pool[p - 1].next; if (p) pool[p - 1].next = h->next; }
    h->used = 0;
    irq_restore(m);
    return 0;
}
static int hnd_enable(struct hnd *pool, int cause, int id, int en) {
    if (id < 1 || id > MAX_HND || !pool[id - 1].used || pool[id - 1].cause != cause) return -1;
    pool[id - 1].enabled = en;
    return 0;
}

/* Walk one cause's handler list on the dispatcher thread: handler(cause, arg, 0). Return values are ignored
 * (all enabled handlers of a cause run, in list order). */
static void run_list(struct hnd *pool, int *head, int cause) {
    int p = head[cause];
    while (p) {
        struct hnd h = pool[p - 1];
        if (h.used && h.enabled) {
            void *f = resolve(&pool[p - 1]);
            if (f) CALL3(f, (uint32_t)cause, h.arg, 0);
            else printf("ps2k: handler %08x (cause %d) not linked, skipped\n", (unsigned)h.addr, cause);
        }
        p = h.next;
    }
}

/* dc_ps2k_post_call queue (single consumer: the dispatcher thread) */
#define MAX_POST 16
static struct { uint32_t fn, arg; } post_q[MAX_POST];
static volatile uint32_t post_head, post_tail;
static void intc_init(void);
void dc_ps2k_post_call(uint32_t mips_fn, uint32_t arg) {
    intc_init();
    irq_mask_t m = irq_disable();
    if (post_tail - post_head < MAX_POST) { post_q[post_tail % MAX_POST].fn = mips_fn; post_q[post_tail % MAX_POST].arg = arg; post_tail++; }
    else printf("ps2k: post_call queue full, %08x dropped\n", (unsigned)mips_fn);
    irq_restore(m);
    intc_kick();
}

static int dmac_en(int ch) { return (dc_hw_r32(D_STAT) >> (16 + ch)) & 1; }   /* D_STAT mask half is the single source */

static void process(void) {
    for (;;) {
        int did = 0;
        irq_mask_t m = irq_disable();
        const uint32_t ready = intc_stat & intc_on;   /* lowest cause first; causes and enables are 0-14 only */
        int cause = -1;
        if (ready) { cause = 0; while (!((ready >> cause) & 1)) cause++; intc_stat &= ~(1u << cause); }
        irq_restore(m);
        if (cause >= 0) {
            did = 1;
            if (cause == 1) {   /* SBUS: per-SBUS-cause handlers first, then plain INTC handlers */
                m = irq_disable(); uint32_t sp = sbus_pend; sbus_pend = 0; irq_restore(m);
                for (int s = 0; s < 32; s++)
                    if (((sp >> s) & 1) && sbus_fn[s]) { void *f = mips_resolve(sbus_fn[s]); if (f) CALL1(f, (uint32_t)s); }
            }
            run_list(intc_h, intc_head, cause);
        }
        m = irq_disable();
        int ch = -1;
        uint32_t dp = dmac_pend;
        if (dp) dp &= dc_hw_r32(D_STAT) >> 16;        /* one look for all channels: VIF1 and GIF stay pending, masked, all through play */
        if (dp) { ch = 0; while (!((dp >> ch) & 1)) ch++; dmac_pend &= ~(1u << ch); }
        irq_restore(m);
        if (ch >= 0) { did = 1; run_list(dmac_h, dmac_head, ch); }
        if (post_head != post_tail) {
            uint32_t fn = post_q[post_head % MAX_POST].fn, arg = post_q[post_head % MAX_POST].arg;
            post_head++;
            void *f = mips_resolve(fn);
            if (f) CALL1(f, arg); else printf("ps2k: posted call %08x not linked, skipped\n", (unsigned)fn);
            did = 1;
        }
        if (!did) return;
    }
}

static uint64_t next_deadline(void) {
    uint64_t d = cpu_deadline_ns;
    for (int i = 0; i < alarm_hi; i++)
        if (alarm_t[i].used && (!d || alarm_t[i].deadline_ns < d)) d = alarm_t[i].deadline_ns;
    return d;
}
static void fire_timers(void) {
    for (;;) {
        uint64_t t = now_ns();
        int fired = 0;
        for (int i = 0; i < alarm_hi; i++) {
            if (!alarm_t[i].used) continue;                /* free slot: no mask pair (one armed after this look kicks
                                                            * the dispatcher, as one armed after the masked look did) */
            irq_mask_t m = irq_disable();
            if (alarm_t[i].used && alarm_t[i].deadline_ns <= t) {
                uint32_t addr = alarm_t[i].addr, arg = alarm_t[i].arg, ticks = alarm_t[i].ticks;
                alarm_t[i].used = 0;   /* one-shot; id free during callback (callback may re-arm) */
                irq_restore(m);
                void *f = mips_resolve(addr);
                if (f) CALL4(f, (uint32_t)(i + 1), ticks, arg, 0);
                else printf("ps2k: alarm callback %08x not linked, skipped\n", (unsigned)addr);
                fired = 1;
            } else irq_restore(m);
        }
        if (cpu_deadline_ns && cpu_deadline_ns <= t) {
            cpu_deadline_ns = 0;   /* real IP7 stays asserted until Compare is rewritten; handlers re-arm via SetCPUTimer */
            void *f = cpu_timer_handler ? mips_resolve(cpu_timer_handler) : 0;
            if (f) CALL3(f, 0, 0, 0);
            fired = 1;
        }
        if (!fired) return;
    }
}

extern volatile uint32_t dc_mips_argsp;   /* dc_mips_rt.c: translated caller's sp, published before each call */
extern volatile uint32_t dc_wide_hi[4];   /* wide_ind.c: upper argument halves published by mips_resolve_w */
extern volatile uint32_t dc_dma_chain_serial __attribute__((weak));   /* dc_ps2hw.c "transfer serial" */
static void *intc_thread(void *p) {
    (void)p;
    dc_vm_tcg_self();
    for (;;) {
        /* This top-priority thread preempts the EE thread holding the CPU token at ANY instruction, e.g. between
         * a translated caller's `dc_mips_argsp = sp` and the callee's entry copy of its stack args. Handlers run
         * translated code that republishes dc_mips_argsp, so it is saved here and restored before blocking:
         * the preempted thread resumes with its own value (as EE interrupt entry/exit preserves the CPU state). */
        if (&dc_dma_chain_serial) dc_dma_chain_serial++;   /* dc_ps2hw.c: game handlers may run in this pass */
        uint32_t saved_argsp = dc_mips_argsp;
        uint32_t saved_hi[4] = {dc_wide_hi[0], dc_wide_hi[1], dc_wide_hi[2], dc_wide_hi[3]};   /* same for mips_resolve_w */
        process();
        fire_timers();
        dc_mips_argsp = saved_argsp;
        for (int k = 0; k < 4; k++) dc_wide_hi[k] = saved_hi[k];
        dc_ps2k_async_check();   /* handlers' wakes already kicked; also a deferred one the holder left itself */
        uint64_t d = next_deadline();
        if (!d) { sem_wait(&intc_wake); continue; }
        uint64_t t = now_ns();
        if (d <= t) continue;
        uint64_t ms = dc_ns_ms(d - t);
        /* block, never spin: this thread has the top priority, and a periodic sub-2 ms alarm (CRI server tick)
         * turned the old busy-wait into 100% CPU, starving the game's main thread. KOS sleeps in 1 ms units, so a
         * callback may run up to ~1 ms late (TODO: TMU-based wake for HSYNC-unit accuracy). */
        sem_wait_timed(&intc_wake, ms >= 2 ? (unsigned)(ms - 1) : 1u);
    }
    return 0;
}

/* I_STAT (0x1000F000) VBLANK_START acknowledgement. The game may wait for VBLANK with interrupts disabled by polling
 * I_STAT and acknowledging the bit itself (libgraph VSync wait 0x658780: DI, write 4, poll bit 2 / flag, write 4,
 * EI): that VBLANK then never reaches the kernel (no SetVSyncFlag write, no INTC handlers). ps2_di masks SH-4
 * interrupts, so a VBLANK during DI is seen as the ASIC pending bit (ASIC_EVT_PVR_VBLANK_BEGIN, 0xA05F6900 bit 3)
 * and its IRQ is delivered after EI: vbs_acked absorbs it. */
static volatile uint32_t vbs_acked;   /* VBLANKs up to this vblank_count were acknowledged by the game (I_STAT W1C) */
static kthread_t *vsync_thr;          /* thread that made the SetVSyncFlag registration */
static uint32_t vsync_reg_count;      /* vblank_count when it was made */
static uint32_t vsync_acks;           /* VBS acknowledgements (I_STAT W1C bit 2) since it was made */
uint32_t vsync_stale;                 /* registrations dropped because their frame was popped (watchdog report) */
static int hw_vblank_pending(void) { return (*(volatile uint32_t *)0xA05F6900u >> 3) & 1; }
uint32_t dc_ps2k_istat_read(void) {
    intc_init();
    uint32_t s = intc_stat & 0x7FFFu;
    if (hw_vblank_pending() && vblank_count + 1 > vbs_acked) s |= 0xCu;
    return s;
}
void dc_ps2k_istat_write(uint32_t v) {   /* write 1 to clear */
    intc_init();
    irq_mask_t m = irq_disable();
    intc_stat &= ~(v & 0x7FFFu);
    if (v & 4u) {
        /* the registration belongs to the next VBLANK; when the game acknowledges a VBLANK that came after the
         * registration itself (its wait exited by polling I_STAT with interrupts disabled), that VBLANK never
         * reaches the kernel and the waiter is gone: the registration is dead (a later write hit a popped frame) */
        /* the libgraph wait acknowledges twice: before its poll and after it; the second acknowledgement means the
         * waiter is done whichever way the poll exited, so a registration the kernel did not consume is dead */
        if ((vsync_flag_ptr || vsync_csr_ptr) &&
            (++vsync_acks >= 2 || vblank_count != vsync_reg_count || hw_vblank_pending())) {
            vsync_flag_ptr = vsync_csr_ptr = 0; vsync_stale++;
        }
        vbs_acked = vblank_count + (uint32_t)hw_vblank_pending();
    }
    irq_restore(m);
}
static void vblank_irq(uint32_t code, void *data) {
    (void)code; (void)data;
    vblank_count++;
    dc_ps2k_async_check();   /* EE interrupt return: a holder spinning in game code with a preemption pending yields */
    if (vblank_count <= vbs_acked) { intc_stat |= 0x8; return; }   /* VBLANK_START already acknowledged by the game */
    /* kernel VBLANK_START work (SetVSyncFlag): *flag = 1, *csr = GS CSR, ONE-SHOT, done here in interrupt context as
     * the EE kernel does at interrupt entry -- before the interrupted code runs another instruction. Deferred to the
     * dispatcher thread, the waiter (libgraph VSync 0x658780, flag/csr = locals of its own frame) could see I_STAT.VBS
     * first, return, and the late write landed in its dead frame (saved PR = 1 -> jump to 1; found with the flycast
     * write guard). A persistent registration did the same at every VBLANK. */
    uint32_t fp = vsync_flag_ptr, cp = vsync_csr_ptr;
    vsync_flag_ptr = vsync_csr_ptr = 0;
    /* A registration can outlive its waiter: the libgraph wait also exits by polling I_STAT.VBS with interrupts
     * disabled and acknowledges that VBLANK itself, so the kernel never consumed it. The next VBLANK would then write
     * into the waiter's popped frame. On the PS2 that is a dead slot of the game's MIPS stack; here translated frames
     * live on the native SH-4 stack and the slot is reused at once (it was func_000D8D70's saved PR -> jump to 1).
     * A pointer into a native stack below the registering thread's current sp addresses a popped frame: dropped. */
    uint32_t lo = fp && cp ? (fp < cp ? fp : cp) : (fp | cp);
    if (lo >= 0x8C000000u && lo < 0x8E000000u && vsync_thr) {
        uint32_t sp = vsync_thr == thd_current ? irq_get_context()->r[15] : vsync_thr->context.r[15];
        if (lo < sp) { fp = cp = 0; vsync_stale++; }
    }
    if (fp) *(volatile uint32_t *)(uintptr_t)fp = 1;
    if (cp) *(volatile uint64_t *)(uintptr_t)cp = dc_hw_r32(GS_CSR);
    intc_stat |= 0xC;
    intc_kick();
}
static void intc_init(void) {
    static int done;
    if (done) return;
    done = 1;
    sem_init(&intc_wake, 0);
    {   /* g57 stk: hw 1772 B (DR + night, game handlers + a page-in): 8 KiB instead of the KOS default 32 KiB,
         * canary-guarded (docs/MEMORY_FIT.md 21, i23) */
        static const kthread_attr_t at = { .create_detached = false, .stack_size = 8192, .prio = 1, .label = "intc" };
        dc_ps2k_intc_thr = dc_thd_create(&at, intc_thread, 0);
        DC_HW_NAME(&intc_wake, "intc wk");
    }
    vblank_handler_add(vblank_irq, 0);
}
uint32_t dc_vblank_count(void) { intc_init(); return vblank_count; }   /* GS CSR.FIELD and frame pacing */

/* ---------------- exported hooks ---------------- */
/* Raise an INTC cause (GS 0, SBUS 1, VIF/VU/IPU 4-8, TIMER0-3 9-12, SFIFO 13, VU0WD 14); delivered when enabled. */
void dc_ps2k_raise_intc(int cause) {
    if (cause < 0 || cause > 14) return;
    intc_init();
    irq_mask_t m = irq_disable(); intc_stat |= 1u << cause; irq_restore(m);
    intc_kick();
}
/* Raise an SBUS interrupt (SIF/IOP side, cause 0-31): runs AddSbusIntcHandler handler, via INTC cause 1. */
void dc_ps2k_raise_sbus(int sbus_cause) {
    if (sbus_cause < 0 || sbus_cause > 31) return;
    intc_init();
    irq_mask_t m = irq_disable(); sbus_pend |= 1u << sbus_cause; intc_stat |= 2u; irq_restore(m);
    intc_kick();
}
/* DMA channel finished: deliver its DMAC handlers if the channel is enabled in D_STAT (else stays pending). */
void dc_ps2k_dmac_complete(int channel) {
    if (channel < 0 || channel > 15) return;
    intc_init();
    irq_mask_t m = irq_disable(); dmac_pend |= 1u << channel; irq_restore(m);
    /* A masked channel stays pending until it is unmasked (dc_ps2k_dmac_unmask): the dispatcher
     * could only look and sleep again. The game never enables VIF1 / GIF, so that was two thread switches for every chain. */
    if (dmac_en(channel)) intc_kick();
}
/* mask bits of D_STAT were written: EnableDmac or the game itself (dc_ps2hw.c) */
void dc_ps2k_dmac_unmask(void) {
    if (dmac_pend & (dc_hw_r32(D_STAT) >> 16)) intc_kick();
}
/* Registered exception-vector handlers (kind 0 = VTLB refill, 1 = VCommon, 2 = VInterrupt). Not deliverable on
 * DC (no MIPS exceptions); exposed so the runtime can consult them. */
uint32_t dc_ps2k_vhandler(int kind, int cause) {
    if (cause < 0) return 0;
    if (kind == 0 && cause < 4) return vtlb_h[cause];
    if (kind == 1 && cause < 16) return vcommon_h[cause];
    if (kind == 2 && cause < 16) return vint_h[cause];
    return 0;
}

/* ---------------- syscalls ---------------- */
static uint32_t set_vec(uint32_t *tab, int lim, uint32_t cause, uint32_t h) {
    if (cause >= (uint32_t)lim) return 0;
    uint32_t old = tab[cause]; tab[cause] = h; return old;
}

static uint32_t intc_call(int n, int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, int *ok) {
    (void)num; (void)t0; (void)t1;
    intc_init();
    switch (n) {
    case 0x05:     /* ResumeIntrDispatch: kernel-internal dispatcher resume; no-op for a direct call */
        return 0;
    case 0x08:     /* ResumeT3IntrDispatch (positive only; -8 is the trampoline return, not ours) */
        if (num < 0) { *ok = 0; return 0; }
        return 0;
    case 0x0A:     /* AddSbusIntcHandler(cause, handler): handler(cause) on SBUS cause; 0 ok, -1 bad cause */
        if (a0 > 31) return (uint32_t)-1;
        sbus_fn[a0] = a1; return 0;
    case 0x0B:     /* RemoveSbusIntcHandler(cause) */
        if (a0 > 31) return (uint32_t)-1;
        sbus_fn[a0] = 0; return 0;
    case 0x0C:     /* Interrupt2Iop(cause): no IOP on DC -> hook if the IOP model installed one */
        if (dc_ps2k_interrupt2iop_hook) dc_ps2k_interrupt2iop_hook((int)a0);
        else { static int warned; if (!warned) { warned = 1; printf("ps2k: Interrupt2Iop(%u) with no IOP hook (ignored)\n", (unsigned)a0); } }
        return 0;
    case 0x0D: return set_vec(vtlb_h, 4, a0, a1);      /* SetVTLBRefillHandler(cause 2/3, handler) -> old */
    case 0x0E: return set_vec(vcommon_h, 16, a0, a1);  /* SetVCommonHandler(cause, handler) -> old */
    case 0x0F: return set_vec(vint_h, 16, a0, a1);     /* SetVInterruptHandler(cause, handler) -> old */
    case 0x10:     /* AddIntcHandler(cause, handler, next, arg) -> id | -1; next = id to insert before, 0 = append */
        if (a0 > 14) return (uint32_t)-1;
        return (uint32_t)hnd_add(intc_h, intc_head, (int)a0, a1, (int)a2, a3);
    case 0x11:     /* RemoveIntcHandler(cause, id) */
        if (a0 > 14) return (uint32_t)-1;
        return (uint32_t)hnd_remove(intc_h, intc_head, (int)a0, (int)a1);
    case 0x12:     /* AddDmacHandler(channel, handler, next, arg) */
        if (a0 > 15) return (uint32_t)-1;
        return (uint32_t)hnd_add(dmac_h, dmac_head, (int)a0, a1, (int)a2, a3);
    case 0x13:     /* RemoveDmacHandler(channel, id) */
        if (a0 > 15) return (uint32_t)-1;
        return (uint32_t)hnd_remove(dmac_h, dmac_head, (int)a0, (int)a1);
    case 0x14: case 0x1A: {   /* EnableIntc(cause) -> 1 if it was disabled */
        if (a0 > 14) return 0;
        irq_mask_t m = irq_disable(); int was = (intc_on >> a0) & 1; intc_on |= 1u << a0; int pend = (intc_stat >> a0) & 1; irq_restore(m);
        if (pend) intc_kick();
        return (uint32_t)!was;
    }
    case 0x15: case 0x1B: {   /* DisableIntc(cause) -> 1 if it was enabled */
        if (a0 > 14) return 0;
        irq_mask_t m = irq_disable(); int was = (intc_on >> a0) & 1; intc_on &= ~(1u << a0); irq_restore(m); return (uint32_t)was;
    }
    case 0x16: case 0x1C: {   /* EnableDmac(cause): D_STAT mask bit 16+cause (written as a reverse-bit toggle) */
        if (a0 > 15) return 0;
        int was = dmac_en((int)a0);
        if (!was) dc_hw_w32(D_STAT, 1u << (16 + a0));   /* a pending one kicks (dc_ps2k_dmac_unmask) */
        return (uint32_t)!was;
    }
    case 0x17: case 0x1D: {   /* DisableDmac(cause) */
        if (a0 > 15) return 0;
        int was = dmac_en((int)a0);
        if (was) dc_hw_w32(D_STAT, 1u << (16 + a0));
        return (uint32_t)was;
    }
    case 0x18: case 0x1E: case 0xFC: case 0xFD: case 0xFE: {   /* SetAlarm(ticks, callback, arg) -> id | -1; ticks = u16 HSYNC units */
        /* Wrapper stubs in the binary: +0xFC SetAlarm, +0xFD ReleaseAlarm, -0xFE iSetAlarm, -0xFF iReleaseAlarm;
         * ps2sdk numbering (+0xFE ReleaseAlarm, -0xFD iSetAlarm) is accepted too: decided by raw sign. */
        if ((n == 0xFD && num > 0) || (n == 0xFE && num > 0)) goto release;
        uint16_t ticks = (uint16_t)a0;
        if (!irq_inside_int()) async_arg_check("alarm", a1, a2);   /* stdio: not with IRQs masked / in IRQ context */
        irq_mask_t m = irq_disable();
        int id = -1;
        for (int i = 0; i < MAX_ALARM; i++)
            if (!alarm_t[i].used) {
                alarm_t[i].used = 1; alarm_t[i].ticks = ticks; alarm_t[i].addr = a1; alarm_t[i].arg = a2;
                alarm_t[i].deadline_ns = now_ns() + hsync_ticks_to_ns(ticks);
                if (i >= alarm_hi) alarm_hi = i + 1;
                id = i + 1; break;
            }
        irq_restore(m);
        if (id > 0) intc_kick();   /* dispatcher recomputes its wait */
        return (uint32_t)id;
    }
    case 0x19: case 0x1F: case 0xFF: release: {   /* ReleaseAlarm(id) -> id | -1 */
        if (a0 < 1 || a0 > MAX_ALARM) return (uint32_t)-1;
        irq_mask_t m = irq_disable();
        int was = alarm_t[a0 - 1].used; alarm_t[a0 - 1].used = 0;
        irq_restore(m);
        return was ? a0 : (uint32_t)-1;
    }
    case 0x5C: return (uint32_t)hnd_enable(intc_h, (int)a0, (int)a1, 1);    /* Enable/DisableIntc/DmacHandler(cause, id) */
    case 0x5D: return (uint32_t)hnd_enable(intc_h, (int)a0, (int)a1, 0);
    case 0x5E: return (uint32_t)hnd_enable(dmac_h, (int)a0, (int)a1, 1);
    case 0x5F: return (uint32_t)hnd_enable(dmac_h, (int)a0, (int)a1, 0);
    case 0x6C: { uint32_t old = cpu_timer_handler; cpu_timer_handler = a0; return old; }   /* SetCPUTimerHandler(handler) -> old */
    case 0x6D: {   /* SetCPUTimer(compare): fire when COP0 Count == compare; 0 disarms. One-shot. */
        irq_mask_t m = irq_disable();
        cpu_deadline_ns = a0 ? now_ns() + dc_cop0_ticks_ns((uint32_t)(a0 - ps2_cop0_count())) : 0;
        irq_restore(m);
        intc_kick();
        return 0;
    }
    case 0x70: return dc_hw_r32(GS_IMR);                                  /* GsGetIMR (low 32 bits; IMR bits 8-14 only) */
    case 0x71: { uint32_t old = dc_hw_r32(GS_IMR); dc_hw_w32(GS_IMR, a0); return old; }   /* GsPutIMR(imr) -> old */
    case 0x73:     /* SetVSyncFlag(u32 *flag, u64 *csr): next VBLANK_START writes *flag=1, *csr=GS CSR once (one-shot) */
        { irq_mask_t m = irq_disable(); vsync_flag_ptr = a0; vsync_csr_ptr = a1; vsync_thr = thd_current; vsync_reg_count = vblank_count; vsync_acks = 0; irq_restore(m); } return 0;
    default:
        *ok = 0;
        return 0;
    }
}
int dc_ps2k_intc(int n, int32_t num, const uint32_t *a, uint32_t *ret) {
    int ok = 1;
    *ret = intc_call(n, num, a[0], a[1], a[2], a[3], a[4], a[5], &ok);
    return ok;
}
