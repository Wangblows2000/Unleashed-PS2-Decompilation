/* dc_vramrd: VRAM (64-bit access area) -> RAM in 32-byte cache-line bursts. docs/GDROM.md "Cost of one L2 copy".
 * The CPU reaches texture memory over SH4 I/F -> root bus (50 MHz, 32 bit) -> PVR I/F (Dreamcast/Dev.Box System
 * Architecture, fig. 2-1); every bus transaction pays the MPX address cycle, 3 programmed waits (WCR2.A1W), 1 idle cycle
 * (WCR1.A1IW) and the VRAM arbitration before its first datum. A P2 fmov.d is one transaction per 8 bytes; a line fill of
 * the operand cache is one per 32. The 64-bit area 0x04000000-0x047FFFFF is cache accessible, R/W (same document, Table
 * 2-3; access units 2/4/32 bytes, Table 2-1).
 * Coherency: VRAM is written through P2 and by DMA, never through the cache, so a line must not outlive its read: ocbi
 * drops it (clean: no write-back) right after its four loads. The caller masks interrupts, so no other code runs between
 * the fill and the ocbi. Every fill starts at the line's first quadword (src 32-aligned): no wraparound burst.
 * Destination: movca.l allocates the line without reading RAM; the four stores overwrite all 32 bytes. */
#ifndef DC_VRAMRD_H
#define DC_VRAMRD_H
#include <stdint.h>
/* lines x 32 bytes, src (any VRAM alias) and dst (cached) 32-aligned; interrupts masked, FPSCR.SZ = 0 on entry */
static inline void dc_vram_rd_lines(void *dst, const void *src, uint32_t lines) {
#ifdef __sh__
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)(((uintptr_t)src & 0x1FFFFFFFu) | 0x80000000u);
    __asm__ volatile(
        "fschg\n"
        "1:\n\t"
        "fmov.d @%1+,dr0\n\t"
        "fmov.d @%1+,dr2\n\t"
        "fmov.d @%1+,dr4\n\t"
        "fmov.d @%1,dr6\n\t"
        "ocbi @%1\n\t"
        "add #8,%1\n\t"
        "movca.l r0,@%0\n\t"
        "add #32,%0\n\t"
        "fmov.d dr6,@-%0\n\t"
        "fmov.d dr4,@-%0\n\t"
        "fmov.d dr2,@-%0\n\t"
        "fmov.d dr0,@-%0\n\t"
        "dt %2\n\t"
        "bf/s 1b\n\t"
        "add #32,%0\n\t"
        "fschg\n"
        : "+r"(d), "+r"(s), "+r"(lines) :: "r0", "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "memory", "t");
#else
    __builtin_memcpy(dst, src, lines * 32);
#endif
}
#endif
