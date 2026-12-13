/* Exact memcpy/memset dispatch (src/platform/dc_memfast.c; docs/SH4ZAM_ADOPTION.md P2). Every memcpy/memset reference
 * of the link reaches __wrap_memcpy/__wrap_memset (Makefile GAME_WRAPS). The SH4ZAM block routines run only where
 * their result is byte-identical to newlib's and they are measured faster (tests/mem/memfast_eq BENCH lines, Flycast);
 * every other call goes to newlib (__real_*). The predicates are pure address arithmetic, also compiled on the host by
 * tests/mem/memfast_pred.c. */
#ifndef DC_MEMFAST_H
#define DC_MEMFAST_H
#include <stddef.h>
#include <stdint.h>

/* Size floors (Flycast, newlib -> SH4ZAM ns): (s - d) % 8 == 0 (FMOV.D blocks) 128 B 1070 -> 1159, 256 B 2035 -> 1395;
 * (s - d) % 8 == 4 (memcpy4) 256 B 2035 -> 2325, 512 B 3960 -> 3248; memset8 64 B 530 -> 503. */
#define DC_MEMFAST_CPY_MIN  256u
#define DC_MEMFAST_CPY4_MIN 512u
#define DC_MEMFAST_SET_MIN  64u
#define DC_MEMFAST_MAX      0x01000000u   /* 16 MiB: no real copy is larger; keeps every end address from wrapping */

/* [lo, hi] (inclusive) is memory that movca.l / FMOV.D may write: P0 (every P0 mapping of the port is main RAM:
 * dc_psmem.c views, ANON, SPR, .cold) or the P1/P2 window of area 3 (system RAM). Never area 0 (G2/AICA/registers),
 * area 1 (VRAM), area 4 (TA), P3 or P4 (store queues). */
static inline int dc_memfast_ram(uint32_t lo, uint32_t hi) {
    if (hi < lo) return 0;
    if (hi < 0x80000000u) return 1;
    return (lo & 0xDC000000u) == 0x8C000000u && !((lo ^ hi) & 0xFC000000u);
}
/* memcpy: src and dst 4-aligned. After the byte prelude that 32-aligns dst, src is 8-aligned ((s - d) % 8 == 0:
 * memcpy32 + memcpy128, n >= 256) or 4-aligned (memcpy4, n >= 512); other relative alignments would end in SH4ZAM's
 * 16-bit or byte loops (no gain). n < 16 MiB, no VA overlap, both ranges RAM. PREF reach: shz_memcpy128 prefetches up
 * to 128 B below its src and shz_memcpy32 one line past the src end, so [s - 128, s + n + 31] must stay in the class:
 * inside one 4 KiB page edge for P0 (a PREF there could translate or fault on a neighbouring page: SH4ZAM_ADOPTION.md
 * H1), inside area 3 for P1/P2. */
static inline int dc_memfast_cpy_ok(uint32_t d, uint32_t s, uint32_t n) {
    if (n - DC_MEMFAST_CPY_MIN >= DC_MEMFAST_MAX - DC_MEMFAST_CPY_MIN || ((s | d) & 3u)) return 0;
    if (((s - d) & 4u) && n < DC_MEMFAST_CPY4_MIN) return 0;
    if (!(d + n <= s || s + n <= d)) return 0;
    if (!dc_memfast_ram(d, d + n - 1u)) return 0;
    if (s < 0x80000000u)
        return s + n + 31u < 0x80000000u && (s & 0xFFFu) >= 128u && !(((s + n + 31u) ^ (s + n - 1u)) & ~0xFFFu);
    return dc_memfast_ram(s - 128u, s + n + 31u);
}
/* memset: 64 <= n < 16 MiB, dst 8-aligned, n % 8 == 0 (shz_memset8), RAM. No PREF. */
static inline int dc_memfast_set_ok(uint32_t d, uint32_t n) {
    return n - DC_MEMFAST_SET_MIN < DC_MEMFAST_MAX - DC_MEMFAST_SET_MIN && !((d | n) & 7u) && dc_memfast_ram(d, d + n - 1u);
}

void *dc_memfast_cpy(void *dst, const void *src, size_t n);
void *dc_memfast_set(void *dst, int c, size_t n);
#endif
