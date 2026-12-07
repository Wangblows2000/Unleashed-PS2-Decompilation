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
    dc_stack_check("syscall");
    int n = num < 0 ? -num : num;
    uint32_t a[6] = { a0, a1, a2, a3, t0, 0 }, r;
    if (dc_ps2k_intc(n, num, a, &r) || dc_ps2k_thread(n, num, a, &r) || dc_ps2k_sys(n, num, a, &r)) return r;
    dc_ps2k_fatal("unknown", num);
    return 0;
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
