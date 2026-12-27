/* dc_vramrd: VRAM (64-bit access area) <-> RAM in 32-byte cache-line bursts. docs/GDROM.md "Cost of one L2 copy".
 * The CPU reaches texture memory over SH4 I/F -> root bus (50 MHz, 32 bit) -> PVR I/F (Dreamcast/Dev.Box System
 * Architecture, fig. 2-1); every bus transaction pays the MPX address cycle, 3 programmed waits (WCR2.A1W), 1 idle cycle
 * (WCR1.A1IW) and the VRAM arbitration before its first datum. A P2 fmov.d is one transaction per 8 bytes; a line fill of
 * the operand cache is one per 32. The 64-bit area 0x04000000-0x047FFFFF is cache accessible, R/W (same document, Table
 * 2-3; access units 2/4/32 bytes, Table 2-1).
 * Coherency: DMA and store queues write VRAM behind the cache, so no VRAM line may stay in it. Reads: ocbi
 * drops it (clean: no write-back) right after its four loads. The caller masks interrupts, so no other code runs between
 * the fill and the ocbi. Every fill starts at the line's first quadword (src 32-aligned): no wraparound burst.
 * Destination: movca.l allocates the line without reading RAM; the four stores overwrite all 32 bytes.
 * Writes (dc_vram_wr_lines): the same way round. The line is built in the cache and ocbp sends it as one 32-byte burst
 * (P1 is copy-back: KOS CCR_CB). They were 8-byte P2 stores, a size Table 2-1 does not list for this area; L2
 * pages copied that way failed their checksum on the console (44 in one session, 2026-12-23) and never on the emulator. */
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
/* lines x 32 bytes, src 8-aligned, dst (any VRAM alias) 32-aligned; interrupts masked, FPSCR.SZ = 0 on entry. The loads
 * come before the movca.l: a source line in the same cache set cannot push the VRAM line out half written. */
static inline void dc_vram_wr_lines(void *dst, const void *src, uint32_t lines) {
#ifdef __sh__
    uint8_t *d = (uint8_t *)(((uintptr_t)dst & 0x1FFFFFFFu) | 0x80000000u);
    const uint8_t *s = (const uint8_t *)src;
    __asm__ volatile(
        "fschg\n"
        "1:\n\t"
        "fmov.d @%1+,dr0\n\t"
        "fmov.d @%1+,dr2\n\t"
        "fmov.d @%1+,dr4\n\t"
        "fmov.d @%1+,dr6\n\t"
        "movca.l r0,@%0\n\t"
        "add #32,%0\n\t"
        "fmov.d dr6,@-%0\n\t"
        "fmov.d dr4,@-%0\n\t"
        "fmov.d dr2,@-%0\n\t"
        "fmov.d dr0,@-%0\n\t"
        "ocbp @%0\n\t"
        "dt %2\n\t"
        "bf/s 1b\n\t"
        "add #32,%0\n\t"
        "fschg\n"
        : "+r"(d), "+r"(s), "+r"(lines) :: "r0", "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "memory", "t");
#else
    __builtin_memcpy(dst, src, lines * 32);
#endif
}
/* The first `lines` x 32 bytes of VRAM (any alias, 32-aligned) that equal src (cached, 4-aligned): how many lines from the start, `lines` = all.
 * Every 32-bit word is compared (the differences of a line are ORed). The words come from VRAM: the caller's write sent the line out
 * of the cache (ocbp), so the first load fills it from there, and ocbi drops it after the last, equal or not. No copy on the stack,
 * no FPU. Interrupts masked. tests/sh4/vramrd.sh */
static inline uint32_t dc_vram_eq_lines(const void *vram, const void *src, uint32_t lines) {
#ifdef __sh__
    const uint32_t *d = (const uint32_t *)(((uintptr_t)vram & 0x1FFFFFFFu) | 0x80000000u), *s = (const uint32_t *)src;
    uint32_t left = lines, a, b, c, e, f, g, h, i, t;
    if (!lines) return 0;
    /* The whole VRAM line first, then the source: the operand cache is direct-mapped, and with both in one set (page copies: one in four) every
     * change from one to the other is a new line fill. Then an xor / or with the next load; a register is loaded again once it is in a. */
    __asm__ volatile(
        "1:\n\t"
        "mov.l @%[d]+,%[a]\n\t"
        "mov.l @%[d]+,%[b]\n\t"
        "mov.l @%[d]+,%[c]\n\t"
        "mov.l @%[d]+,%[e]\n\t"
        "mov.l @%[d]+,%[f]\n\t"
        "mov.l @%[d]+,%[g]\n\t"
        "mov.l @%[d]+,%[h]\n\t"
        "mov.l @%[d],%[i]\n\t"
        "ocbi @%[d]\n\t"
        "mov.l @%[s]+,%[t]\n\t"
        "xor %[t],%[a]\n\t"  "mov.l @%[s]+,%[t]\n\t"
        "xor %[t],%[b]\n\t"  "mov.l @%[s]+,%[t]\n\t"
        "or %[b],%[a]\n\t"  "mov.l @%[s]+,%[b]\n\t"
        "xor %[t],%[c]\n\t"  "mov.l @%[s]+,%[t]\n\t"
        "or %[c],%[a]\n\t"  "mov.l @%[s]+,%[c]\n\t"
        "xor %[b],%[e]\n\t"  "mov.l @%[s]+,%[b]\n\t"
        "or %[e],%[a]\n\t"  "mov.l @%[s]+,%[e]\n\t"
        "xor %[t],%[f]\n\t"
        "or %[f],%[a]\n\t"
        "xor %[c],%[g]\n\t"
        "or %[g],%[a]\n\t"
        "xor %[b],%[h]\n\t"
        "or %[h],%[a]\n\t"
        "xor %[e],%[i]\n\t"
        "or %[i],%[a]\n\t"
        "tst %[a],%[a]\n\t"
        "bf/s 2f\n\t"
        "add #4,%[d]\n\t"
        "dt %[n]\n\t"
        "bf 1b\n"
        "2:"
        : [d] "+r"(d), [s] "+r"(s), [n] "+r"(left), [a] "=&r"(a), [b] "=&r"(b), [c] "=&r"(c), [e] "=&r"(e), [f] "=&r"(f), [g] "=&r"(g), [h] "=&r"(h), [i] "=&r"(i), [t] "=&r"(t)
        : : "memory", "t");
    return lines - left;
#else
    uint32_t k = 0;
    while (k < lines && !__builtin_memcmp((const uint8_t *)vram + 32 * k, (const uint8_t *)src + 32 * k, 32)) k++;
    return k;
#endif
}
#endif
