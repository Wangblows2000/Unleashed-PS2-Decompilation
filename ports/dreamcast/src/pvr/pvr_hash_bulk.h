#ifndef PVR_HASH_BULK_H
#define PVR_HASH_BULK_H
/* pvr_hash_update for the runtime's per-upload hash (xfer_feed): the same result, the bulk in groups of four word pairs
 * (one 32-byte line, one loop branch and an unconditional prefetch 64 bytes ahead while that stays inside the buffer:
 * the positions pvr_hash_pairs prefetches), so a flycast block covers 32 bytes instead of 8. Separate from pvr_hash.h,
 * which the build-time texture converter compiles (Makefile PVRTEX_DEPS): a change there reconverts every texture.
 * Host check: tests/pvr/test_hash_bulk.c. */
#include "pvr_hash.h"

#define PVR_HASH_G4(o)  { const uint32_t x0 = w[o], x1 = w[o + 1]; a = (a ^ x0) * PVR_HASH_PA; b = (b ^ x1) * PVR_HASH_PB; \
                          c += x0 + (x1 << 1); }
static inline void pvr_hash_pairs4(pvr_hash_t *s, const uint8_t *p, uint32_t npairs) {
    if (((uintptr_t)p & 3) || npairs < 12) { pvr_hash_pairs(s, p, npairs); return; }
    uint32_t a = s->a, b = s->b, c = s->c;
    const uint32_t *w = (const uint32_t *)p;
    uint32_t g = (npairs - 5) >> 2;                  /* groups at pair i = 4k with i + 8 < npairs: prefetch pair i + 8 */
    const uint32_t rest = npairs - 4 * g;
    do {
#if defined(__sh__)
        __builtin_prefetch(w + 16);
#endif
        PVR_HASH_G4(0) PVR_HASH_G4(2) PVR_HASH_G4(4) PVR_HASH_G4(6)
        w += 8;
    } while (--g);
    for (g = rest >> 2; g; g--, w += 8) { PVR_HASH_G4(0) PVR_HASH_G4(2) PVR_HASH_G4(4) PVR_HASH_G4(6) }
    for (g = rest & 3; g; g--, w += 2) PVR_HASH_G4(0)
    s->a = a; s->b = b; s->c = c;
}
#undef PVR_HASH_G4
static inline void pvr_hash_update4(pvr_hash_t *s, const void *data, uint32_t len) {
    const uint8_t *p = (const uint8_t *)data;
    if (s->n) {                                   /* complete a carried pair */
        uint32_t k = 8 - s->n; if (k > len) k = len;
        memcpy(s->carry + s->n, p, k); s->n += k; p += k; len -= k;
        if (s->n < 8) return;
        pvr_hash_pairs(s, s->carry, 1); s->n = 0;
    }
    pvr_hash_pairs4(s, p, len >> 3);
    if (len & 7) { memcpy(s->carry, p + (len & ~7u), len & 7); s->n = len & 7; }
}
#endif
