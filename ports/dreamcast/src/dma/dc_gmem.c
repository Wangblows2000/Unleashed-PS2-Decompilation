/* Drop-in replacements for the game's EE newlib memcpy 0x0067EB10 and memmove 0x0067EBC0 (see docs/DMA.md T9).
 *
 * Original behaviour (translated MIPS, build/game/mips2c/func_0067EB10.cpp / func_0067EBC0.cpp):
 *  - memcpy: if n >= 32 and src|dst 16-byte aligned: 2 x 16-byte quad copies per iteration, then 8-byte copies,
 *    then bytes; otherwise a byte loop. Every step loads before it stores and walks forward with a chunk <= the
 *    distance between the buffers, so the result for ANY overlap is that of a forward byte copy:
 *    dst[i] = src[i] in increasing i (for src < dst < src + n the first dst - src bytes repeat). Returns dst.
 *  - memmove: src < dst < src + n -> backward byte copy, else the memcpy forward path. That is exactly ISO memmove.
 * The misaligned case of the original runs a byte loop (emulator: 15 MB/s vs newlib memcpy 39-66 MB/s).
 *
 * dc_game_memcpy keeps the forward-copy result for every overlap case and the quad path for the 16-aligned case;
 * only the misaligned non-destructive case changes mechanism (newlib memcpy / memmove, same bytes).
 * dc_game_memmove is newlib memmove (identical result by definition).
 * Not reproduced: the debug ring entry the translated functions write to dc_trace[] on every call. */
#include <stdint.h>
#include <string.h>
#include "dc_dma.h"

/* forward copy, 16-byte aligned src and dst, safe when dst <= src or the buffers are disjoint */
static void fwd_quad(uint8_t *d, const uint8_t *s, uint32_t n) {
    uint64_t *dq = (uint64_t *)d; const uint64_t *sq = (const uint64_t *)s;
    while (n >= 32) {
        uint64_t a = sq[0], b = sq[1]; dq[0] = a; dq[1] = b;
        uint64_t c = sq[2], e = sq[3]; dq[2] = c; dq[3] = e;
        sq += 4; dq += 4; n -= 32;
    }
    while (n >= 8) { *dq++ = *sq++; n -= 8; }
    d = (uint8_t *)dq; s = (const uint8_t *)sq;
    while (n--) *d++ = *s++;
}

uint32_t dc_game_memcpy(uint32_t dst, uint32_t src, uint32_t n) {
    uint8_t *d = (uint8_t *)(uintptr_t)dst;
    const uint8_t *s = (const uint8_t *)(uintptr_t)src;
    if (dst - src < n) {                     /* src <= dst < src + n: forward byte copy (pattern repeat) */
        if (dst != src)
            for (uint32_t i = 0; i < n; i++) { d[i] = s[i]; __asm__ volatile("" ::: "memory"); }
        return dst;
    }
    if (n >= 32 && !((dst | src) & 15)) fwd_quad(d, s, n);     /* original fast path */
    else if (src - dst >= n) memcpy(d, s, n);                  /* disjoint */
    else memmove(d, s, n);                                     /* dst < src overlapping: forward == memmove */
    return dst;
}

uint32_t dc_game_memmove(uint32_t dst, uint32_t src, uint32_t n) {
    memmove((void *)(uintptr_t)dst, (const void *)(uintptr_t)src, n);
    return dst;
}
