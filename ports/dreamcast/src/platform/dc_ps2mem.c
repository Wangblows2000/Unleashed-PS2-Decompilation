/* PS2 libc memcpy 0x0067EB10 (src/game/sdk_map.txt alias; host test tests/asm_c/test_ps2mem.sh).
 * Original (EE newlib, 176 B): a0 dst, a1 src, a2 count; when count >= 32 and dst | src is 16-aligned, 32-byte lq / sq
 * blocks then 8-byte ld / sd, the rest (or everything) byte by byte, all ascending; returns dst. Its blocks only run
 * with dst - src a multiple of 16, so a block never reads a byte it writes and every read sees the earlier writes:
 * for every overlap the result is the byte-wise forward copy. Not newlib's memcpy (no overlap contract; SH newlib may
 * copy downwards). Here: dst inside (src, src + count) -> that forward copy (the original's "smear"); dst == src or
 * count 0 -> nothing changes; dst below src and overlapping -> memmove (a forward copy reads every source byte before
 * it is overwritten, so it equals the copy through a temporary); disjoint -> memcpy (the link's --wrap dispatch,
 * src/platform/dc_memfast.c). b194p DR: the translation spent 439 samples in its byte loop (unaligned copies). */
#include <stddef.h>
#include <stdint.h>
#include <string.h>

__attribute__((optimize("no-tree-loop-distribute-patterns")))
void *dc_ps2_memcpy(void *dst, const void *src, size_t n) {
    uint8_t *d = (uint8_t *)dst; const uint8_t *s = (const uint8_t *)src;
    if (!n || d == s) return dst;
    if (d > s && d < s + n) {   /* forward overlap: byte i reads src + i after byte i - (dst - src) wrote it */
        for (size_t k = 0; k < n; k++) d[k] = s[k];
        return dst;
    }
    if (d < s && d + n > s) return memmove(dst, src, n);
    return memcpy(dst, src, n);
}
