/* 'DCZ3' / 'DCZ4' stream decoder (dc_lzs.h): LZ4 sequences, streamed input, contiguous output. */
#include "dc_lzs.h"
#include <string.h>

/* forward copy, two bytes per step (each pair is loaded before it is stored): exact for disjoint ranges and for
 * d >= s + 2 (matches with offset >= 2: the pattern repeats). As src/mem/dc_lzp.c cpy2. */
static inline void lzs_cpy2(uint8_t *d, const uint8_t *s, uint32_t n) {
    if (n & 1) *d++ = *s++;
    for (n >>= 1; n; n--) { uint8_t a = s[0], b = s[1]; d[0] = a; d[1] = b; d += 2; s += 2; }
}

long dc_lzs_decode(uint8_t *out, size_t cap, const uint8_t *in, size_t in_len, dc_inflate_refill refill, void *user) {
    uint8_t *op = out, *const oend = out + cap;
    const uint8_t *ip = in, *iend = in + in_len;
#define FILL() do { size_t n_ = 0; if (!refill || refill(user, &ip, &n_) || !n_) return -1; iend = ip + n_; } while (0)
#define BYTE(v) do { if (ip == iend) FILL(); (v) = *ip++; } while (0)
    while (op < oend) {
        uint32_t t, L, M, off, b, room;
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
            if (L >= 32) memcpy(op, ip, L); else lzs_cpy2(op, ip, L);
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
        {
            const uint8_t *m = op - off;
            if (off >= M && M >= 32) memcpy(op, m, M);
            else if (off >= 2) lzs_cpy2(op, m, M);
            else memset(op, *m, M);
            op += M;
        }
    }
#undef BYTE
#undef FILL
    return (long)cap;
}
