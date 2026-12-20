#include "dc_stackguard.h"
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
#include "dc_ps2k.h"
#include <kos.h>
#include <arch/arch.h>
#include <stdio.h>

void dc_trace_dump(void);
void dc_ps2k_fatal(const char *what, int num) {
    dc_trace_dump();
    printf("GAME: PS2 kernel service %s (syscall %d / 0x%x) not implemented\n", what, num, num < 0 ? -num : num);
    arch_exit();
}

uint32_t ps2_syscall(int32_t num, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0) {
#ifndef DC_RELEASE
    dc_stack_check("syscall");   /* dev: guard words, round robin (dc_stackguard.c) */
#endif
    int n = num < 0 ? -num : num;
    uint32_t a[6] = { a0, a1, a2, a3, t0, 0 }, r;
    /* thread / semaphore calls first: they are most syscalls (CRI ADXPS2 lock/unlock, about 27k/s) and the INTC module
     * owns none of 0x20-0x49, so the order changes no result */
    if (dc_ps2k_thread(n, num, a, &r) || dc_ps2k_intc(n, num, a, &r) || dc_ps2k_sys(n, num, a, &r)) {
        if (dc_ps2k_pending) dc_ps2k_thread_poll();   /* EE reschedules on syscall return: deferred preemption */
        return r;
    }
    dc_ps2k_fatal("unknown", num);
    return 0;
}

/* ---------------- COP0 Status / interrupt enable ----------------
 * EE: Status.EIE (bit 16) gates all interrupts; DI/EI clear/set it. Code uses DI/EI as critical sections
 * against interrupt handlers AND thread switches (EE scheduling is interrupt/syscall driven). On DC the
 * equivalent is masking KOS interrupts (which also stops pre-emption). Nesting follows the EE: DI when
 * already disabled is a no-op; EI re-enables. */
/* EIE is per thread: on the EE it is part of the thread context, and so is a KOS thread's SR. EIE is therefore read
 * from the current SR.IMASK; DI masks, EI unmasks (DI twice + EI once = enabled, as on the EE). The earlier global
 * EIE flag + one saved mask leaked: a thread that blocked inside DI (sem_wait in a kernel service) while another
 * thread ran DI/EI resumed with a masked SR and EIE = 1, so its own EI was a no-op and it stayed masked for good;
 * a cold page-in there is fatal (docs/MEMORY_FIT.md section 13, tests/mem/eitest.c). */
static inline int sr_masked(void) { uint32_t sr; __asm__ volatile("stc sr, %0" : "=r"(sr)); return (sr & 0xF0u) != 0; }
uint32_t ps2_cop0_status(void) { return sr_masked() ? 0x00000001u : 0x00010001u; }
/* The token holder's EIE is also tracked in dc_ee_run_di (dc_ps2k_thread.c): its native waits inside DI are not
 * interrupt windows, and EI is a poll point (the EE takes a pending interrupt right after EI). */
void ps2_di(void) { (void)irq_disable(); if (thd_current == dc_ee_run_k) dc_ee_run_di = 1; }
void ps2_ei(void) {
    irq_enable();
    if (thd_current == dc_ee_run_k) { dc_ee_run_di = 0; if (dc_ps2k_pending) dc_ps2k_thread_poll(); }
}
void ps2_cop0_set_status(uint32_t v) { if (v & 0x10000u) ps2_ei(); else ps2_di(); }
/* COP0 Count: EE counts at the CPU clock (294.912 MHz). Derived from the KOS ns timer. */
#include "dc_ps2k_time.h"
uint32_t ps2_cop0_count(void) { struct timespec t = timer_gettimespec(); return dc_cop0_count_at((uint64_t)t.tv_sec, (uint32_t)t.tv_nsec); }
