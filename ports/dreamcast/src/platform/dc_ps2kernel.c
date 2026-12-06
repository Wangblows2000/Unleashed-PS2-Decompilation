/* PS2 EE kernel services for translated/retained game code, implemented on KallistiOS.
 *
 * Translated code reaches here from MIPS `syscall` (v1 = number; negative numbers are the interrupt-context
 * "i" variants of the same service). Numbering follows the EE kernel syscall table.
 *
 * Behavioural notes (also in docs/COMPATIBILITY.md):
 *  - PS2 threads -> KOS threads. EE scheduling is strictly priority based without time slicing between
 *    equal priorities; KOS time-slices equal priorities. Priorities keep their order (lower = higher).
 *  - Interrupt handlers (AddIntcHandler) run in a dedicated top-priority KOS thread woken by the KOS
 *    vblank IRQ, not in IRQ context (translated code needs a normal stack). They still pre-empt game threads.
 *    VBLANK_START (cause 2) and VBLANK_END (cause 3) are both delivered at the DC vblank.
 *  - Semaphores -> KOS semaphores (count / max count kept here). */
#include <kos.h>
#include <kos/thread.h>
#include <kos/sem.h>
#include <arch/cache.h>
#include <dc/vblank.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>

void *mips_resolve(uint32_t addr);
typedef uint32_t (*mips_fn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                            float, float, float, float, float, float, float, float);
#define CALL1(f, a)    ((mips_fn)(f))((a), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
#define CALL2(f, a, b) ((mips_fn)(f))((a), (b), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)

void dc_trace_dump(void);
static void ps2k_fatal(const char *what, int num) {
    dc_trace_dump();
    printf("GAME: PS2 kernel service %s (syscall %d / 0x%x) not implemented\n", what, num, num < 0 ? -num : num);
    arch_exit();
}

/* ---------------- interrupt handlers ---------------- */
#define MAX_INTC 16
static struct { int used, cause, enabled; void *fn; uint32_t arg; } intc[MAX_INTC];
static int intc_enabled[16];
static semaphore_t intc_wake;
static kthread_t *intc_thr;
static volatile int intc_pending_vblank;

static void *intc_thread(void *p) {
    (void)p;
    for (;;) {
        sem_wait(&intc_wake);
        while (intc_pending_vblank > 0) {
            intc_pending_vblank--;
            for (int cause = 2; cause <= 3; cause++) {
                if (!intc_enabled[cause]) continue;
                for (int i = 0; i < MAX_INTC; i++)
                    if (intc[i].used && intc[i].cause == cause) CALL2(intc[i].fn, (uint32_t)cause, intc[i].arg);
            }
        }
    }
    return 0;
}
static volatile uint32_t vblank_count;
static void intc_init(void);
uint32_t dc_vblank_count(void) { intc_init(); return vblank_count; }   /* GS CSR.FIELD and frame pacing */
static void vblank_irq(uint32_t code, void *data) {
    (void)code; (void)data;
    vblank_count++;
    intc_pending_vblank++;
    sem_signal(&intc_wake);
}
static void intc_init(void) {
    static int done;
    if (done) return;
    done = 1;
    sem_init(&intc_wake, 0);
    intc_thr = thd_create(0, intc_thread, 0);
    thd_set_prio(intc_thr, 1);
    vblank_handler_add(vblank_irq, 0);
}

/* ---------------- threads ---------------- */
#define MAX_THR 64
typedef struct { uint32_t status, func, stack, stack_size, gp, init_prio, cur_prio, attr, option; } ps2_thread_param;
static struct { int used; kthread_t *k; uint32_t func, stack_size, prio, arg; semaphore_t wake; int wakeups; } thr[MAX_THR];

static void *thread_entry(void *p) {
    int id = (int)(uintptr_t)p;
    CALL1(mips_resolve(thr[id].func), thr[id].arg);
    return 0;
}
static int cur_thread_id(void) {
    kthread_t *k = thd_get_current();
    for (int i = 1; i < MAX_THR; i++) if (thr[i].used && thr[i].k == k) return i;
    return 1;   /* the KOS main thread is the PS2 main thread (id 1) */
}

/* ---------------- semaphores ---------------- */
#define MAX_SEMA 128
typedef struct { int32_t count, max_count, init_count, wait_threads; uint32_t attr, option; } ps2_sema_param;
static struct { int used; semaphore_t s; int max; } sema[MAX_SEMA];

uint32_t ps2_syscall(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0) {
    int n = num < 0 ? -num : num;
    (void)t0;
    switch (n) {
    case 0x10: {   /* AddIntcHandler(cause, handler, next, arg) */
        intc_init();
        for (int i = 0; i < MAX_INTC; i++)
            if (!intc[i].used) {
                intc[i].used = 1; intc[i].cause = (int)a0; intc[i].fn = (a0 == 2 || a0 == 3) ? mips_resolve(a1) : (void *)(uintptr_t)a1; intc[i].arg = a3;
                if (a0 != 2 && a0 != 3) printf("ps2k: intc handler %08x for cause %u registered (PS2 timer/hardware interrupt: not delivered on DC yet)\n", (unsigned)a1, (unsigned)a0);
                return (uint32_t)(i + 1);
            }
        return (uint32_t)-1;
    }
    case 0x11:     /* RemoveIntcHandler(cause, id) */
        if (a1 >= 1 && a1 <= MAX_INTC) intc[a1 - 1].used = 0;
        return 0;
    case 0x14:     /* EnableIntc(cause) */
        if (a0 < 16) { int was = intc_enabled[a0]; intc_enabled[a0] = 1; return (uint32_t)!was; }
        return 0;
    case 0x15:     /* DisableIntc(cause) */
        if (a0 < 16) { int was = intc_enabled[a0]; intc_enabled[a0] = 0; return (uint32_t)was; }
        return 0;
    case 0x20: {   /* CreateThread(ThreadParam*) */
        const ps2_thread_param *tp = (const ps2_thread_param *)(uintptr_t)a0;
        for (int i = 2; i < MAX_THR; i++)
            if (!thr[i].used) {
                memset(&thr[i], 0, sizeof thr[i]);
                thr[i].used = 1; thr[i].func = tp->func; thr[i].stack_size = tp->stack_size; thr[i].prio = tp->init_prio;
                sem_init(&thr[i].wake, 0);
                return (uint32_t)i;
            }
        return (uint32_t)-1;
    }
    case 0x22: {   /* StartThread(id, arg) */
        int id = (int)a0;
        if (id < 2 || id >= MAX_THR || !thr[id].used) return (uint32_t)-1;
        thr[id].arg = a1;
        kthread_attr_t at = { .create_detached = true, .stack_size = thr[id].stack_size < 0x8000 ? 0x8000 : thr[id].stack_size,
                              .prio = (prio_t)(thr[id].prio < 2 ? 2 : thr[id].prio), .label = "ps2" };
        thr[id].k = thd_create_ex(&at, thread_entry, (void *)(uintptr_t)id);
        return thr[id].k ? (uint32_t)id : (uint32_t)-1;
    }
    case 0x23: case 0x24:   /* ExitThread / ExitDeleteThread */
        thd_exit(0);
        return 0;
    case 0x29: {   /* ChangeThreadPriority(id, prio) */
        int id = a0 ? (int)a0 : cur_thread_id();
        kthread_t *k = id == 1 ? thd_get_current() : thr[id].k;
        if (id != 1 && id < MAX_THR) thr[id].prio = a1;
        if (k && id == cur_thread_id()) thd_set_prio(k, (prio_t)(a1 < 2 ? 2 : a1));
        else if (k) thd_set_prio(k, (prio_t)(a1 < 2 ? 2 : a1));
        return 0;
    }
    case 0x2B:     /* RotateThreadReadyQueue(prio) */
        thd_pass();
        return 0;
    case 0x2F:     /* GetThreadId */
        return (uint32_t)cur_thread_id();
    case 0x32: {   /* SleepThread */
        int id = cur_thread_id();
        if (id == 1) { thd_sleep(1); return 0; }
        sem_wait(&thr[id].wake);
        return 0;
    }
    case 0x33: {   /* WakeupThread(id) / iWakeupThread */
        int id = (int)a0;
        if (id >= 2 && id < MAX_THR && thr[id].used) sem_signal(&thr[id].wake);
        return 0;
    }
    case 0x40: {   /* CreateSema(SemaParam*) */
        const ps2_sema_param *sp = (const ps2_sema_param *)(uintptr_t)a0;
        for (int i = 1; i < MAX_SEMA; i++)
            if (!sema[i].used) {
                sema[i].used = 1; sema[i].max = sp->max_count;
                sem_init(&sema[i].s, sp->init_count);
                return (uint32_t)i;
            }
        return (uint32_t)-1;
    }
    case 0x41:     /* DeleteSema(id) */
        if (a0 < MAX_SEMA && sema[a0].used) { sem_destroy(&sema[a0].s); sema[a0].used = 0; }
        return a0;
    case 0x42: case 0x43:   /* SignalSema / iSignalSema */
        if (a0 < MAX_SEMA && sema[a0].used) {
            if (sema[a0].max <= 0 || sem_count(&sema[a0].s) < sema[a0].max) sem_signal(&sema[a0].s);
            return a0;
        }
        return (uint32_t)-1;
    case 0x44:     /* WaitSema(id) */
        if (a0 < MAX_SEMA && sema[a0].used) { sem_wait(&sema[a0].s); return a0; }
        return (uint32_t)-1;
    case 0x45: case 0x46:   /* PollSema / iPollSema: id on success, -1 if count is zero */
        if (a0 < MAX_SEMA && sema[a0].used) return sem_trywait(&sema[a0].s) == 0 ? a0 : (uint32_t)-1;
        return (uint32_t)-1;
    case 0x64: case 0x68:   /* FlushCache(mode) / iFlushCache: write back data cache (DMA coherency) */
        dcache_flush_all();
        return 0;
    /* SIF (EE<->IOP link). There is no IOP on DC: IOP services (sound, pad, disc, memory card) are replaced
     * at their EE-side library entry points. The DMA-chain reset is a no-op; SIF registers are kept here so
     * code that polls them sees consistent values (SMFLAG reports the IOP as booted/initialised). */
    case 0x78:     /* sceSifSetDChain / isceSifSetDChain */
        return 0;
    case 0x79: case 0x7A: {   /* sceSifSetReg(reg, val) / sceSifGetReg(reg) */
        static uint32_t sifreg[32] = { [4] = 0x60000 };   /* SIF_REG_SMFLAG: SIF_STAT_SIFINIT|CMDINIT */
        uint32_t r = a0 & 0x80000000u ? 16 + (a0 & 15) : (a0 & 15);
        if (n == 0x79) { uint32_t old = sifreg[r]; sifreg[r] = a1; return old; }
        return sifreg[r];
    }
    case 0x3D:     /* SetupHeap(start, size): heap is fixed by dc_psmem (RAM-backed PS2 range); returns its end */
    case 0x3E: {   /* EndOfHeap: end of the RAM-backed heap above _end (original sbrk bounds against it) */
        extern uint32_t dc_psheap_end(void);
        return dc_psheap_end();
    }
    case 0x7F:     /* GetMemorySize: PS2 EE RAM */
        return 32u << 20;
    default:
        ps2k_fatal("unknown", num);
        return 0;
    }
}

/* ---------------- COP0 Status / interrupt enable ----------------
 * EE: Status.EIE (bit 16) gates all interrupts; DI/EI clear/set it. Code uses DI/EI as critical sections
 * against interrupt handlers AND thread switches (EE scheduling is interrupt/syscall driven). On DC the
 * equivalent is masking KOS interrupts (which also stops pre-emption). Nesting follows the EE: DI when
 * already disabled is a no-op; EI re-enables. */
static int ps2_eie = 1;
static irq_mask_t ps2_saved_irq;
uint32_t ps2_cop0_status(void) { return ps2_eie ? 0x00010001u : 0x00000001u; }
void ps2_di(void) { if (ps2_eie) { ps2_saved_irq = irq_disable(); ps2_eie = 0; } }
void ps2_ei(void) { if (!ps2_eie) { ps2_eie = 1; irq_restore(ps2_saved_irq); } }
void ps2_cop0_set_status(uint32_t v) { if (v & 0x10000u) ps2_ei(); else ps2_di(); }
/* COP0 Count: EE counts at the CPU clock (294.912 MHz). Derived from the KOS ns timer. */
uint32_t ps2_cop0_count(void) { return (uint32_t)(timer_ns_gettime64() * 294912ull / 1000000ull); }
