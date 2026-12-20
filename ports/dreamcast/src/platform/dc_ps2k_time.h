/* dc_ps2k_time.h: the EE kernel shims' time conversions without 64-bit software division (libgcc __udivdi3, ~0.5 k
 * instructions a call; the alarm conversion ran with IRQs masked). The CRI server re-arms a sub-2 ms alarm from its own
 * callback, so SetAlarm and the dispatcher's wait computation run ~500-1000 times a second.
 * Every result equals the u64 formula it replaces (tests/asm_c/test_ps2ktime.c: exhaustive / random against the u64
 * and 128-bit forms). 32-bit divisions by constants only (multiplies). */
#ifndef DC_PS2K_TIME_H
#define DC_PS2K_TIME_H
#include <stdint.h>

/* SetAlarm: t HSYNC periods (u16, NTSC 15.734264 kHz) in ns = floor(t * 1e12 / 15734264) (< 2^32 for t <= 65535).
 * 1e12 / 15734264 = 125e9 / 1966783 = Q + R / D; floor(t * R / D) by long division of t in two 8-bit digits. */
#define DC_HS_D 1966783u
#define DC_HS_Q ((uint32_t)(125000000000ull / DC_HS_D))
#define DC_HS_R ((uint32_t)(125000000000ull % DC_HS_D))
static inline uint32_t dc_hsync_ticks_ns(uint32_t t) {
    t &= 0xFFFFu;
    uint32_t x = (t >> 8) * DC_HS_R, q1 = x / DC_HS_D, y = (x - q1 * DC_HS_D) * 256u + (t & 0xFFu) * DC_HS_R;
    return t * DC_HS_Q + q1 * 256u + y / DC_HS_D;
}
/* ns -> whole ms: 32-bit when the span is below 4.29 s (every alarm span; a CPU-timer span can be longer) */
static inline uint64_t dc_ns_ms(uint64_t ns) {
    return (uint32_t)(ns >> 32) ? ns / 1000000ull : (uint64_t)((uint32_t)ns / 1000000u);
}
/* COP0 Count (294.912 MHz) at uptime sec s + nsec ns (nsec < 1e9), low 32 bits:
 * s * 294912000 + floor(nsec * 4608 / 15625). Equal to (u32)(ns * 294912 / 1e6) while that product fits 64 bits (17.4 h
 * of uptime) and exact after it (the old form wrapped there). */
static inline uint32_t dc_cop0_count_at(uint64_t sec, uint32_t nsec) {
    uint32_t a = nsec / 15625u, b = nsec - a * 15625u;
    return (uint32_t)sec * 294912000u + a * 4608u + b * 4608u / 15625u;
}
/* SetCPUTimer: x Count ticks in ns = floor(x * 1e6 / 294912) = floor(x * 15625 / 4608) */
static inline uint64_t dc_cop0_ticks_ns(uint32_t x) {
    uint32_t q = x / 4608u, r = x - q * 4608u;
    return (uint64_t)q * 15625u + r * 15625u / 4608u;
}
#endif
