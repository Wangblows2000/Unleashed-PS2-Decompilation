/* PS2 SDK libkernel timer module -> KallistiOS timers.
 * The original module (0x00689280-0x0068A42C) drives EE Timer 1 hardware (0x10000800) and its interrupt.
 * Game code uses only the system-time API (callers in 0x000E3100-0x000E3290, decomp C):
 *   GetTimerSystemTime   0x0068A3B8  -> bus-clock ticks (EE bus 147.456 MHz, constant 0x08CA0000 in the
 *                                       original conversion); callers keep the low 32 bits.
 *   TimerBusClock2USec   0x0068A170  (u64 clocks, int *sec, int *usec)
 *   InitTimer            0x00689280  called from the static-init table; returns 0 (KOS timer always runs).
 * Same units and conversion as the original, so time differences computed by game code are unchanged. */
#include <arch/timer.h>
#include <stdint.h>

#define EE_BUSCLK 147456000ull

long dc_GetTimerSystemTime(void) {
    uint64_t ns = timer_ns_gettime64();
    return (long)(uint32_t)(ns * (EE_BUSCLK / 1000ull) / 1000000ull);   /* ns * 147456 / 1e6 */
}

void dc_TimerBusClock2USec(uint64_t clocks, int *sec, int *usec) {
    uint64_t s = clocks / EE_BUSCLK;
    *sec = (int)s;
    *usec = (int)((clocks - s * EE_BUSCLK) * 1000000ull / EE_BUSCLK);
}

int dc_InitTimer(int prescale) { (void)prescale; return 0; }
