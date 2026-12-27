/* Native, exact replacement of the NN texture part of a material's GS packet (ld --wrap, Makefile GAME_WRAPS): the
 * translated func_005242A0 (called by the material setup 0x5246B0) and func_0052AAC0 (by 0x52AF30) are the same code
 * twice, but for the words named below; here one body serves both. Same memory writes, same callee calls, same v0.
 * Host test tests/asm_c/test_nntex.sh against bin2asm + mips2c of the originals.
 *
 * p = the material's texture block {flags +0, wrap mode +4 (u16), texture id +6 (u16), offset u / v +8 / +0xC, LOD
 * word +0x10, +0x14 / +0x16 mip words, clamp region +0x18..0x1E}. Texture = *(*0x873CC8 + 4) + 80 id (none: -1). The
 * upload callback *0x873D48 (&texture, 1) runs when the id is not the last one (0x89C964): < 0 is returned as it is,
 * 2 adds a TEXFLUSH entry. Packet entries (packet *0x873D40, index *0x873D44: value +0x10, register +0x18):
 * 0x3B TEXA, 8 CLAMP_1 (only on a change or with a region; shadow 0x89C96C), 0x14 TEX1_1, 6 TEX0_1. Then the texture
 * offset: to VU1 (0x8A4300, VU address 0xDA, shadow 0x89C974 / 978), or with 0x89C938 & 0x18 (environment map)
 * + 0.5 into the texture matrix 0x76B560 (0x5242A0) / 0x76B9C0 (0x52AAC0).
 * 0x52AAC0 alone: 0x89C918 set = the fixed texture registers 0x89C0E0 / 0x89C110, no upload; and its TEX words come
 * from the texture the callback was given, not from the one it may have put in its place. */
#include <stdint.h>
#include "dc_gspacket.h"

#define NX_W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define NX_H(a) (*(volatile uint16_t *)(uintptr_t)(a))
#define NX_F(a) (*(volatile float *)(uintptr_t)(a))
#define NX_I    0x00873D44u
#define NX_P    0x00873D40u
#define NX_D24  0x00873D24u

typedef struct { volatile uint32_t key; void *volatile fn; } nx_ic_t;   /* = mips2c's dc_ic_t */
void *dc_ic_miss_w(nx_ic_t *ic, uint32_t addr, uint32_t h1, uint32_t h2, uint32_t h3);   /* gamelink wide_ind.c */
uint32_t func_00537D40(uint32_t g, uint32_t vu, uint32_t s, uint32_t n);
typedef uint32_t (*nx_fn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                          float, float, float, float, float, float, float, float);

/* The original's packet entries, or (GP_NO_REC not set: the game) the registers as records at once, no packet: dc_gspacket.h dc_gp_put */
#ifdef GP_NO_REC
#define NX_PUT(k, reg, lo, hi) (o = nx_put(o, reg, lo, hi))
static inline uint32_t nx_put(uint32_t e, uint32_t reg, uint32_t lo, uint32_t hi) {
    NX_W(e + 0x10) = lo; NX_W(e + 0x14) = hi;
    NX_W(e + 0x18) = reg; NX_W(e + 0x1C) = 0;
    return e + 16;
}
#else
#define NX_PUT(k, reg, lo, hi) dc_gp_put(k, reg, lo, hi)
#endif

__attribute__((noinline)) uint32_t nx_tex(uint32_t p, uint32_t b) {   /* b: 0x52AAC0 */
#ifdef GP_NO_REC
    uint32_t flush = 0;
#endif
#ifndef __sh__
    static   /* host test: an address below 4 GB */
#endif
    uint32_t slot[1];
    const uint32_t tab = NX_W(0x00873CC8u), id = NX_H(p + 6);
    if (!tab) return (uint32_t)-1;
    const uint32_t t = NX_W(tab + 4);
    if (!t) return (uint32_t)-1;
    uint32_t e = t + id * 80u, r = e;   /* e: the slot word; r: where the registers come from */
    if (b && NX_W(0x0089C918u)) r = *(volatile uint8_t *)(uintptr_t)(e + 8) == 9 ? 0x0089C110u : 0x0089C0E0u;
    else {
        const uint32_t cb = NX_W(0x00873D48u);
        if (cb && NX_W(0x0089C964u) != id) {
            static nx_ic_t ic;   /* the callback rarely changes */
            const uint32_t k1 = ic.key; void *g = ic.fn; const uint32_t k2 = ic.key;
            if (__builtin_expect(k1 != cb || k2 != cb, 0)) g = dc_ic_miss_w(&ic, cb, 0, 0, 0);
            slot[0] = e;
            const uint32_t v = ((nx_fn)g)((uint32_t)(uintptr_t)slot, 1, 0, 0, 0, 0, 0, 0,
                                                                   0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            if ((int32_t)v < 0) return v;
            e = *(volatile uint32_t *)slot;
            if (!b) r = e;
#ifdef GP_NO_REC
            flush = v == 2;
#else
            dc_gp_begin();                                        /* (the callback has sent the picture; TEXFLUSH: nothing here waits for it) */
#endif
        }
        NX_W(0x0089C964u) = id;
        NX_W(0x0089C968u) = 0xFFFFFFFFu;
    }
#ifdef GP_NO_REC
    const uint32_t i0 = NX_W(NX_I), p0 = NX_W(NX_P) + (i0 << 4);
    uint32_t o = p0;
    if (flush) o = nx_put(o, 0x3F, 0, 0);
#endif
    uint32_t x0l = NX_W(r + 0x10), x0h = NX_W(r + 0x14), x1h = NX_W(r + 0x1C);
    const uint32_t x1l = NX_W(r + 0x18), w = NX_W(p + 0x10), f = NX_W(p), c = NX_H(p + 4);
    NX_PUT(GP_K_TEXA, 0x3B, w & 0xFFFF, (w >> 16) & 0xFF);
    if ((c & 0xA) || c != NX_W(0x0089C96Cu)) {
        uint32_t lo = c, hi = 0;
        NX_W(0x0089C96Cu) = c;
        if (c & 2) lo |= (uint32_t)NX_H(p + 0x18) << 4 | (uint32_t)NX_H(p + 0x1A) << 14;
        if (c & 8) { const uint32_t u = NX_H(p + 0x1C); lo |= u << 24; hi = u >> 8 | (uint32_t)NX_H(p + 0x1E) << 2; }
        NX_PUT(GP_K_CLAMP, 8, lo, hi);
    }
    if (f & 0x10) x1h &= ~4u;
    if (!(f & 1)) {
        const uint32_t m = f & 0xF;
        x1h = (x1h & ~0x18u) | (m == 4 ? 2u : m == 2 ? 1u : 3u) << 3;
    }
    if ((x0l & 0x1C) && !(NX_W(e + 0x4C) & 0x1000)) {
        x0l = (x0l & ~0x00180001u) | (uint32_t)(NX_H(p + 0x14) & 3) << 19 | (f >> 6 & 1);
        x0h = (x0h & ~0xFFFu) | (NX_H(p + 0x16) & 0xFFFu);
    }
    NX_PUT(GP_K_TEX1, 0x14, x0l, x0h);
    NX_PUT(GP_K_TEX0, 6, x1l, x1h);
#ifdef GP_NO_REC
    NX_W(NX_I) = i0 + ((o - p0) >> 4);
#endif
    const int zero = (f & 0x20000000u) != 0;
    const float u = zero ? 0.0f : NX_F(p + 8), v = zero ? 0.0f : NX_F(p + 0xC);
    NX_W(NX_D24) = 0;
    if (NX_W(0x0089C938u) & 0x18) {
        const uint32_t d = b ? 0x0076B9C0u : 0x0076B560u;
        NX_F(d) = 0.5f + u; NX_F(d + 4) = 0.5f + v;
        return 1;
    }
    if (!(u == NX_F(0x0089C974u) && v == NX_F(0x0089C978u))) {
        NX_F(0x008A4300u) = u; NX_F(0x008A4304u) = v; NX_F(0x008A4310u) = 1.0f; NX_F(0x008A4314u) = 1.0f;
        func_00537D40(NX_W(0x00873F48u), 0xDA, 0x008A4300u, 3);
        NX_F(0x0089C974u) = u; NX_F(0x0089C978u) = v;
    }
    if (!zero) NX_W(NX_D24) = 1;
    return 1;
}
#ifdef GP_NO_REC   /* the packet form (test_nnmat, test_nntex); the game's only callers were the two set-ups in dc_nnmat.c, which take nx_tex */
uint32_t __wrap_func_005242A0(uint32_t a0) { return nx_tex(a0, 0); }
uint32_t __wrap_func_0052AAC0(uint32_t a0) { return nx_tex(a0, 1); }
#endif
