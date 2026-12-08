/* PS2 SDK libkernel timer module -> KallistiOS timers.
 * The original module (0x00689280-0x0068A42C) drives EE Timer 1 hardware (0x10000800) and its interrupt.
 * Game code uses only the system-time API (callers in 0x000E3100-0x000E3290, decomp C):
 *   GetTimerSystemTime   0x0068A3B8  -> bus-clock ticks (EE bus 147.456 MHz, constant 0x08CA0000 in the
 *                                       original conversion); callers keep the low 32 bits.
 *   TimerBusClock2USec   0x0068A170  (u64 clocks, int *sec, int *usec)
 *   InitTimer            0x00689280  called from the static-init table; returns 0 (KOS timer always runs).
 * Same units and conversion as the original, so time differences computed by game code are unchanged.
 * No 64-bit division (libgcc __udivdi3 was ~14 % of busy CPU in the startup wait loop, docs/SH4_PERF.md): every
 * division is u32 by a constant. Results are bit-identical to the u64 formulas (tests/asm_c/test_ps2timer.c);
 * GetTimerSystemTime stays exact past the 34.7 h uptime where the old ns * 147456 product overflowed. */
#include <arch/timer.h>
#include <kos/timer.h>
#include <stdint.h>

#define EE_BUSCLK 147456000u    /* = 2250 << 16 */

long dc_GetTimerSystemTime(void) {
    timespec_t t = timer_gettimespec();
    /* ticks = sec * 147456000 + floor(nsec * 147456 / 1e6); 147456 / 1e6 = 2304 / 15625; nsec = a * 15625 + b */
    uint32_t ns = (uint32_t)t.tv_nsec, a = ns / 15625u, b = ns - a * 15625u;
    return (long)((uint32_t)t.tv_sec * EE_BUSCLK + a * 2304u + b * 2304u / 15625u);
}

void dc_TimerBusClock2USec(uint64_t clocks, int *sec, int *usec) {
    /* s = clocks / (2250 << 16) = (clocks >> 16) / 2250: long division of the 48-bit value in 16-bit digits */
    uint32_t hi = (uint32_t)(clocks >> 32), lo = (uint32_t)clocks;
    uint32_t q2 = (hi >> 16) / 2250u, r = (hi >> 16) - q2 * 2250u;
    uint32_t x = r << 16 | (hi & 0xFFFFu), q1 = x / 2250u;
    r = x - q1 * 2250u;
    x = r << 16 | (lo >> 16);
    uint32_t q0 = x / 2250u;
    r = x - q0 * 2250u;
    uint32_t rem = r << 16 | (lo & 0xFFFFu);                  /* clocks % 147456000 */
    *sec = (int)(q1 << 16 | q0);                              /* low 32 bits of s, as (int)s did */
    /* rem * 1e6 / 147456000 = rem * 125 / 18432 = floor(floor(rem * 125 / 2048) / 9), rem = h * 2048 + l */
    *usec = (int)(((rem >> 11) * 125u + ((rem & 2047u) * 125u >> 11)) / 9u);
    (void)q2;
}

int dc_InitTimer(int prescale) { (void)prescale; return 0; }
