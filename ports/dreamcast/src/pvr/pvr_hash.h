#ifndef PVR_HASH_H
#define PVR_HASH_H
/* Identity hash of a GS IMAGE transfer (the bytes the game uploads), shared by the build-time texture converter
 * (assets/tools/pvrtex: host build of this header through pvrhash.c) and the runtime lookup (src/pvr/gs_pvr.c).
 * 64-bit result from two independent multiplicative lanes over little-endian 32-bit word pairs (lane a: even words,
 * lane b: odd words, FNV-style xor-multiply) plus an additive lane; the byte count seeds all lanes. Two lanes keep the
 * SH-4 multiplier busy without a serial dependency per word. Streaming: the transfer may arrive in pieces of any
 * size (state carries up to 7 bytes); the tail is zero-padded to a word pair. Not cryptographic: a record is also
 * matched on the byte count and the view parameters. */
#include <stdint.h>
#include <string.h>

typedef struct { uint32_t a, b, c, n; uint8_t carry[8]; } pvr_hash_t;

#define PVR_HASH_PA 0x01000193u
#define PVR_HASH_PB 0x2545F491u
static inline void pvr_hash_init(pvr_hash_t *s, uint32_t nbytes) {
    s->a = 0x811C9DC5u ^ nbytes; s->b = 0x9E3779B9u + nbytes * PVR_HASH_PA; s->c = nbytes; s->n = 0;
}
static inline void pvr_hash_pairs(pvr_hash_t *s, const uint8_t *p, uint32_t npairs) {
    uint32_t a = s->a, b = s->b, c = s->c;
    if (((uintptr_t)p & 3) == 0) {
        const uint32_t *w = (const uint32_t *)p;
        for (uint32_t i = 0; i < npairs; i++, w += 2) {
#if defined(__sh__)
            if ((i & 3) == 0 && i + 8 < npairs) __builtin_prefetch(w + 16);   /* stays inside the buffer */
#endif
            uint32_t x0 = w[0], x1 = w[1];
            a = (a ^ x0) * PVR_HASH_PA; b = (b ^ x1) * PVR_HASH_PB; c += x0 + (x1 << 1);
        }
    } else {
        for (uint32_t i = 0; i < npairs; i++, p += 8) {
            uint32_t x0, x1; memcpy(&x0, p, 4); memcpy(&x1, p + 4, 4);
            a = (a ^ x0) * PVR_HASH_PA; b = (b ^ x1) * PVR_HASH_PB; c += x0 + (x1 << 1);
        }
    }
    s->a = a; s->b = b; s->c = c;
}
static inline void pvr_hash_update(pvr_hash_t *s, const void *data, uint32_t len) {
    const uint8_t *p = (const uint8_t *)data;
    if (s->n) {                                   /* complete a carried pair */
        uint32_t k = 8 - s->n; if (k > len) k = len;
        memcpy(s->carry + s->n, p, k); s->n += k; p += k; len -= k;
        if (s->n < 8) return;
        pvr_hash_pairs(s, s->carry, 1); s->n = 0;
    }
    pvr_hash_pairs(s, p, len >> 3);
    if (len & 7) { memcpy(s->carry, p + (len & ~7u), len & 7); s->n = len & 7; }
}
static inline uint64_t pvr_hash_final(pvr_hash_t *s) {
    if (s->n) { memset(s->carry + s->n, 0, 8 - s->n); pvr_hash_pairs(s, s->carry, 1); s->n = 0; }
    uint32_t hi = s->a ^ (s->c * 0x9E3779B1u), lo = s->b + ((s->c >> 7) | (s->c << 25));
    return ((uint64_t)hi << 32) | lo;
}
static inline uint64_t pvr_hash(const void *data, uint32_t nbytes) {
    pvr_hash_t s; pvr_hash_init(&s, nbytes); pvr_hash_update(&s, data, nbytes); return pvr_hash_final(&s);
}
#endif
