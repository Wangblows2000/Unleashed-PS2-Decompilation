/* dc_coldsum.h: the checksum of a 64 KiB .cold page (dc_cold.c: every page-in against COLDSUM.BIN, every L2 slot read
 * against the sum of the page as written). Host test: tests/mem/coldsum_host.c against tools/coldsum.py. */
#ifndef DC_COLDSUM_H
#define DC_COLDSUM_H
#include <stdint.h>
#define DC_COLDSUM_PAGE 65536u
#define DC_COLDSUM_PART 4096u                         /* COLDSUM.BIN: one 16-bit sum per 4 KiB part, 16 a page */
/* a = rotl(a, 1) + w[2i], b = rotl(b, 3) ^ w[2i+1] over the part, folded to 16 bits (the sums of COLDSUM.BIN, tools/coldsum.py); eight
 * pairs per turn (8.4 instructions a pair, 11 with one pair per turn: one hash per page-in is ~2/3 of an L2 hit's
 * instructions, the copy is the rest) */
#define SUM_PAIR { uint32_t x = *w++, y = *w++; a = (a << 1 | a >> 31) + x; b = (b << 3 | b >> 29) ^ y; }
static inline uint32_t sum_fold(uint32_t a, uint32_t b) { a ^= b * 2654435761u; return (a ^ a >> 16) & 0xFFFFu; }
static inline uint32_t sum_part(const void *p) {      /* 32-bit loads only (any memory, VRAM included) */
    const volatile uint32_t *w = (const volatile uint32_t *)p;
    uint32_t a = 0, b = 0;
    for (uint32_t n = DC_COLDSUM_PART / 64; n; n--) { SUM_PAIR SUM_PAIR SUM_PAIR SUM_PAIR SUM_PAIR SUM_PAIR SUM_PAIR SUM_PAIR }
    return sum_fold(a, b);
}
#undef SUM_PAIR
/* the sum of a page from those of its 16 parts, in order (s starts at 0); one wrong part always changes it */
static inline uint32_t sum_join(uint32_t s, uint32_t part) { return (s << 5 | s >> 27) + part; }
static inline uint32_t sum64k(const void *p) {
    uint32_t s = 0;
    for (uint32_t o = 0; o < DC_COLDSUM_PAGE; o += DC_COLDSUM_PART) s = sum_join(s, sum_part((const uint8_t *)p + o));
    return s;
}
/* The same sum in pieces, for data kept in VRAM (dc_zram.c, dc_vmem.c): a, b start at 0; every piece but the last is a
 * multiple of 8 bytes, the last a multiple of 4. */
static inline void sum_run(uint32_t *pa, uint32_t *pb, const void *p, uint32_t n) {
    const uint32_t *w = (const uint32_t *)p;
    uint32_t a = *pa, b = *pb;
#pragma GCC unroll 8
    for (uint32_t k = n >> 3; k; k--) { uint32_t x = *w++, y = *w++; a = (a << 1 | a >> 31) + x; b = (b << 3 | b >> 29) ^ y; }
    if (n & 4) a = (a << 1 | a >> 31) + *w;
    *pa = a; *pb = b;
}
static inline uint32_t sum_fin(uint32_t a, uint32_t b) { return a ^ (b * 2654435761u); }
#endif
