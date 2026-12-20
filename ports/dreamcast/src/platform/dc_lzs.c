/* 'DCZ3' / 'DCZ4' stream decoder (dc_lzs.h): LZ4 sequences, streamed input, contiguous output.
 * Two paths, same output:
 *  - fast: a sequence with fewer than 15 literals and a match of at most 18 bytes (both length nibbles < 15; 81% of
 *    the sequences of the AFS sample, tests/gdrom/mk_lzbench.py), whose 17 worst-case input bytes are in the current
 *    span and whose 32 worst-case output bytes fit: no per-byte input checks, no truncation logic.
 *  - general: anything else (length extensions, span ends, the end of the output, heads), byte-wise input.
 * Match copies use 32-bit moves when source and destination have the same alignment (offset a multiple of 4: 60% of
 * the output bytes of the sample, game data is 4-byte structured). SH-4 has no unaligned loads, so every other copy
 * is bytes. Flycast SH-4, 96 real AFS streams (tests/gdrom/lzbench.c, EMULATOR): 0.85x the time of the b190 decoder,
 * 0.42x inflate. Checks: make -f tests/gdrom/Makefile lzafs hostab (every stream of a real LZ AFS, any span / head). */
#include "dc_lzs.h"
#include <string.h>

/* no compiler-made memcpy/memmove for the copy loops: an overlapping match is not a memmove */
#pragma GCC optimize ("no-tree-loop-distribute-patterns")

typedef uint32_t __attribute__((may_alias)) lzs_u32;

/* Forward copy of n bytes, exact for disjoint ranges and for d >= s + 4 (a match with offset >= 4 repeats its
 * pattern): each 32-bit word is loaded after every byte it covers was stored. */
static inline void lzs_cpy4(uint8_t *d, const uint8_t *s, uint32_t n) {
    uint32_t k;
    if (n >= 8 && !(((uintptr_t)d ^ (uintptr_t)s) & 3)) {
        uint32_t a = -(uintptr_t)d & 3, w;           /* bytes to the next word boundary */
        for (k = 0; k < a; k++) d[k] = s[k];
        d += a; s += a; n -= a;
        for (w = 0; w < n / 4; w++) ((lzs_u32 *)d)[w] = ((const lzs_u32 *)s)[w];
        d += n & ~3u; s += n & ~3u; n &= 3;
    }
    for (k = 0; k < n; k++) d[k] = s[k];             /* indexed loops: GCC makes them mov.b @Rm+ / dt / mov.b */
}
/* Match of n bytes at offset off (1 <= off <= bytes already written): the LZ (byte-by-byte forward) semantics. */
static inline void lzs_match(uint8_t *op, uint32_t off, uint32_t n) {
    const uint8_t *m = op - off;
    if (off >= 4) {
        if (off >= n && n >= 32) memcpy(op, m, n);
        else lzs_cpy4(op, m, n);
    } else if (off == 1) memset(op, *m, n);
    else for (uint32_t k = 0; k < n; k++) op[k] = m[k];   /* offsets 2, 3: each byte was written before it is read */
}

long dc_lzs_decode(uint8_t *out, size_t cap, const uint8_t *in, size_t in_len, dc_inflate_refill refill, void *user) {
    uint8_t *op = out, *const oend = out + cap;
    const uint8_t *ip = in, *iend = in + in_len;
    /* refill() writes a temporary, never &ip: with ip's address taken, every byte store through op (uint8_t may
     * alias anything) would force ip out to the stack and back in each copy loop */
#define FILL() do { const uint8_t *p_ = 0; size_t n_ = 0; if (!refill || refill(user, &p_, &n_) || !n_) return -1; ip = p_; iend = p_ + n_; } while (0)
#define BYTE(v) do { if (ip == iend) FILL(); (v) = *ip++; } while (0)
    while (op < oend) {
        uint32_t t, L, M, off, b, room;
        if (__builtin_expect((size_t)(iend - ip) >= 17 && (size_t)(oend - op) >= 32 && (t = *ip) < 0xF0 && (t & 15) != 15, 1)) {
            ip++;                                /* fast: 1 + <= 14 + 2 input bytes, <= 14 + 18 output bytes */
            L = t >> 4;
            for (uint32_t k = 0; k < L; k++) op[k] = ip[k];
            op += L; ip += L;
            off = ip[0] | (uint32_t)ip[1] << 8; ip += 2;
            if (!off || off > (uint32_t)(op - out)) return -1;
            lzs_match(op, off, (t & 15) + 4);
            op += (t & 15) + 4;
            continue;
        }
        BYTE(t);
        L = t >> 4;
        if (L == 15) do { BYTE(b); L += b; } while (b == 255);
        room = (uint32_t)(oend - op);
        if (L >= room) {                    /* the output ends inside (or right after) these literals */
            L = room;
            while (L) {
                uint32_t k;
                if (ip == iend) FILL();
                k = (uint32_t)(iend - ip); if (k > L) k = L;
                memcpy(op, ip, k); op += k; ip += k; L -= k;
            }
            break;
        }
        if (L <= (uint32_t)(iend - ip)) {   /* common: the literals are inside the span */
            if (L >= 32) memcpy(op, ip, L);
            else for (uint32_t k = 0; k < L; k++) op[k] = ip[k];
            op += L; ip += L;
        } else while (L) {
            uint32_t k;
            if (ip == iend) FILL();
            k = (uint32_t)(iend - ip); if (k > L) k = L;
            memcpy(op, ip, k); op += k; ip += k; L -= k;
        }
        if (iend - ip >= 2) { off = ip[0] | (uint32_t)ip[1] << 8; ip += 2; }
        else { BYTE(off); BYTE(b); off |= b << 8; }
        M = t & 15;
        if (M == 15) do { BYTE(b); M += b; } while (b == 255);
        M += 4;
        if (!off || off > (uint32_t)(op - out)) return -1;
        room = (uint32_t)(oend - op);
        if (M > room) M = room;             /* a head: stop when out is full */
        lzs_match(op, off, M);
        op += M;
    }
#undef BYTE
#undef FILL
    return (long)cap;
}
