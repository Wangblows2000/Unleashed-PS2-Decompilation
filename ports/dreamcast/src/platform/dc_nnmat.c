/* Native, exact replacement of the NN material setup 0x52AF30 (asm fallback; ld --wrap, Makefile GAME_WRAPS). Same
 * contract as src/platform/dc_csdfast.c: the same memory writes, the same callee calls with the arguments the
 * translation passes, the same v0. Host test tests/asm_c/test_nnmat.sh against bin2asm + mips2c of the original.
 *
 * func_0052AF30 (obj): per draw, the material of obj (obj+0x34 & 0x1FF00000: func_00531770 (all argument registers),
 *   material block 0x8728C0, forced; else obj+0x1C, forced = obj+0x38) -> GS register packet. Material m = block+4,
 *   flags = block+0. m+0x40 & 0x10: returns 0. m+0x40 & 8 sets 0x89C914 = 1, else "lit" = 0x89C914; m+0x40 &
 *   0x40000000 forces; not forced and obj+0 == obj+4: returns 1. Then 0x89C938 = table 0x89C6A0[32 * 0x89C91C] << 8
 *   (after the m+0x44 / m+0x40 bits set 0x89C920 / 0x89C8F0 / 0x89C91C), and the mode byte 0x89C924 picks: 0 -> draw;
 *   0x80 -> func_00529C50 (0, 0|1, 0|1, *0x873E94) and flush; 0x10 -> func_00529DB0 (obj+0) and flush; 8 / 0x40 / 4
 *   -> flush; 0x20 -> draw, then a 0-state GS write; 2 -> returns 1; 1 with *0x873E88 == 0 -> draw the default
 *   material 0x76B650 (flags 0x400, lit); else draw. Flush: GS state write (0x89C930, 0), packet {0x47 *0x768CA8,
 *   0x4E table[*0x768C84]}, sent; returns 1. Draw: func_0052C090, func_00523BC0; flags 0x400: GS state (computed
 *   word, written only when it changed), func_00536390 + 005363B0 (lit: the translation moved to +0x10) or
 *   005363C0, packet {0x42 alpha, 0x47 m+0x3C, 0x4E table[m+0x40 bit 16]}, with state bit 0x10 the blend mode of
 *   m+0x50 (0x2000 / 0x400: 0x89C938 |= 8 / 0x10 and *0x873C90 = *0x873D10, inlined func_0051E4D0) and
 *   func_0052AAC0 (m+0x50, ...); sent. Flags 0x800: the two-layer material at block+4: GS state pair, per layer
 *   func_00536390 / 005363A0 (+0x70) / 005363B0 or 005363C0 / 005363D0, the two blend modes (+0x50, +0xC0: 0x89C938
 *   bits), packet entries 0x42+k / 0x47+k / 0x4E+k of both layers, func_0052A450 (+0x50, +0xC0); sent. Then 0x89C940.
 *   Inlined: func_00538270 (packet entry: two 64-bit stores), func_005381A0 (GIF tag), func_005363E0 (GS state block,
 *   here in this frame), func_0051E4D0 (one store). Packet = *0x873D40 (0x89EB80), index *0x873D44.
 * b105 DR PROF (windows 10-12, self): 0.25 ms/frame.
 * func_005246B0 (obj): the same for the other draw list (0x522D50 / 0x29BCB0, about 50 an update), without modes and state masks: below. */
#include <stdint.h>
#include "dc_gspacket.h"

#define NM_W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define NM_U8(a) (*(volatile uint8_t *)(uintptr_t)(a))
#define NM_A(p) ((uint32_t)(uintptr_t)(p))
#define NM_ARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, \
    float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define NM_F f12, f13, f14, f15, f16, f17, f18, f19

uint32_t func_00531770(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_00529DB0(uint32_t);
uint32_t func_00529C50(float, float, float, float);
uint32_t func_00520B00(uint32_t);
uint32_t func_00536940(void);
uint32_t func_00536390(uint32_t);
uint32_t func_005363A0(uint32_t);
uint32_t func_005363C0(uint32_t);
uint32_t func_005363D0(uint32_t);
uint32_t func_00536410(uint32_t);
uint32_t func_00538210(uint32_t);
uint32_t func_00536420(uint32_t);
uint32_t func_005242A0(uint32_t);
uint32_t func_00524A50(uint32_t, float, float, float, float, float, float, float, float);
uint32_t func_0052AAC0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                       float, float, float, float, float, float, float, float);
uint32_t func_0052A450(uint32_t, uint32_t, float, float, float, float, float, float, float, float);

#define G_P    0x00873D40u   /* packet pointer */
#define G_M    0x00873D14u   /* state mask */
#define G_I    0x00873D44u   /* packet index */
#define G_O    0x00873D18u   /* state or-bits */
#define G_T    0x00873D10u
#define G_C90  0x00873C90u   /* func_0051E4D0's word */
#define PKT    0x0089EB80u
#define N914   0x0089C914u
#define N938   0x0089C938u
#define N930   0x0089C930u
#define N958   0x0089C958u
#define N97C   0x0089C97Cu
#define N980   0x0089C980u
#define TAB64  0x00768C88u   /* u64 [2]: the 0x4E entry values */

/* The words above by a base register each (a load of an address constant less a word): g = 0x873D10, n = 0x89C910, l = 0x89C958 */
typedef uint32_t __attribute__((may_alias)) nm_u;
#define NM_BASE(v, a) nm_u *v = (nm_u *)(uintptr_t)(a); __asm__("" : "+r"(v))
enum { gT, gM, gO, g1C, g24 = 5, gP = 12, gI, n910 = 0, n914, n91C = 3, n920, n924, n930 = 8, n938 = 10, n940 = 12, l958 = 0, l95C, l960, l97C = 9, l980 };
/* The lines read later in a material's set-up, asked for early. The material: colours 0x00-0x2F, words 0x3C-0x48 and the texture block at 0x50
 * (0x5242A0 / 0x52AAC0, dc_nntex.c); then the texture's entry (80 bytes: registers at 0x10, flags at 0x4C). */
#define NM_PREF(a) __builtin_prefetch((const void *)(uintptr_t)(a))
static inline __attribute__((always_inline)) void nm_ahead(uint32_t m) { NM_PREF(m + 0x40); NM_PREF(m); NM_PREF(m + 0x20); NM_PREF(m + 0x60); }
static inline __attribute__((always_inline)) void nm_tex_ahead(uint32_t m) {
    const uint32_t tab = NM_W(0x00873CC8u), t = tab ? NM_W(tab + 4) : 0;
    if (!t) return;
    const uint32_t e = t + *(volatile uint16_t *)(uintptr_t)(m + 0x56) * 80u;
    NM_PREF(e + 0x10); NM_PREF(e + 0x4C);
}
/* func_00538270 (packet, index, reg, value): the index word is bumped before (the caller's delay slot) */
static inline __attribute__((always_inline)) void nm_pk(uint32_t reg, uint32_t lo, uint32_t hi) {
    const uint32_t i = NM_W(G_I), p = NM_W(G_P);
    NM_W(G_I) = i + 1;
    const uint32_t e = p + (i << 4);
    NM_W(e + 0x18) = reg; NM_W(e + 0x1C) = 0;
    NM_W(e + 0x10) = lo; NM_W(e + 0x14) = hi;
}
#define NM_PK64(reg, addr) nm_pk(reg, NM_W(addr), NM_W((addr) + 4))
/* func_005381A0 (PKT, 0x100, index) + func_00538210 (the result) */
static __attribute__((noinline)) void nm_send_to(uint32_t pkt) {   /* out of line: one per draw */
    NM_BASE(g, G_T);
    const uint32_t n = g[gI];
    uint32_t p = 0;
    if (!(0x100u < (n << 4) + 16u)) {
        nm_u *const t = (nm_u *)(uintptr_t)pkt;
        t[0] = n | 0x8000u; t[1] = (uint32_t)((int32_t)n >> 31) | 0x10000000u;
        t[2] = 0xE; t[3] = 0;
        p = pkt;
    }
    g[gP] = p;
    func_00538210(p);
}
#define nm_send() nm_send_to(PKT)
/* func_005363E0 (b, x, y) + func_00536410 (b) */
#ifndef GP_NO_REC
#define nm_gs(b, x, y) ((void)(b), dc_gp_state(x, y))
#else
static __attribute__((noinline)) void nm_gs(uint32_t *b, uint32_t x, uint32_t y) {
    b[0] = 0x8001u; b[1] = 0x10000000u; b[2] = 0xE; b[3] = 0;
    b[5] = y; b[4] = x; b[6] = 0x1B; b[7] = 0;
    func_00536410(NM_A(b));
}
#endif
#define NM_BLEND1(x) { const uint32_t m_ = (x) & 0x7F00;                                                         \
        if (m_ == 0x2000) { NM_W(N938) = NM_W(N938) | 8; NM_W(G_C90) = NM_W(G_T); }                                \
        else if (m_ == 0x400) { NM_W(N938) = NM_W(N938) | 0x10; NM_W(G_C90) = NM_W(G_T); } }
/* a material's three packet entries {0x42 alpha, 0x47 m+0x3C, 0x4E table}, the index moved on once; returns the table's low word */
#ifndef GP_NO_REC
/* the material's own three registers, as records; then those of its texture (dc_nntex.c), without the packet at PKT */
uint32_t nx_tex(uint32_t p, uint32_t b);
static inline __attribute__((always_inline)) void nm_regs(const uint32_t m) {
    const nm_u *const t = (const nm_u *)(uintptr_t)m;
    dc_gp_begin();
    const uint32_t x = t[18], y = t[15];
    const nm_u *const q = (const nm_u *)(uintptr_t)(TAB64 + ((uint32_t)!(t[16] & 0x10000u) << 3));
    const uint32_t lo = q[0], hi = q[1];
    dc_gp_put(GP_K_ALPHA, 0x42, x & 0xFF, (x >> 16) & 0xFF);
    dc_gp_put(GP_K_TEST, 0x47, y, 0);
    dc_gp_put(GP_K_ZBUF, 0x4E, lo, hi);
}
#else
static inline __attribute__((always_inline)) uint32_t nm_three(nm_u *const g, const uint32_t m, const uint32_t i) {
    nm_u *const e = (nm_u *)(uintptr_t)(g[gP] + (i << 4) + 0x10);
    const nm_u *const t = (const nm_u *)(uintptr_t)m;
    const uint32_t x = t[18], y = t[15];
    const nm_u *const q = (const nm_u *)(uintptr_t)(TAB64 + ((uint32_t)!(t[16] & 0x10000u) << 3));
    const uint32_t lo = q[0], hi = q[1];
    e[0] = x & 0xFF; e[1] = (x >> 16) & 0xFF; e[2] = 0x42; e[3] = 0;
    e[4] = y; e[5] = 0; e[6] = 0x47; e[7] = 0;
    e[8] = lo; e[9] = hi; e[10] = 0x4E; e[11] = 0;
    g[gI] = i + 3;
    return lo;
}
#endif
/* A mesh set that went the short way under a prelit program (dc_nm_alike) left the material's colours (0x1F0-0x1F2) unsent: whose they are, 0: none.  They go out where the
 * original would draw on with them and send none: a set of the same material behind it, a mode that draws without a material. */
static uint32_t nm_lag;
static __attribute__((noinline, cold)) void nm_late(void) { const uint32_t m = nm_lag; nm_lag = 0; func_00536390(m); }
/* The two rare parts of 0x52AF30, out of the usual path's code lines.
 * The mode byte: 0 draw, 1 done (returns 1), 2 draw and a 0-state GS write behind it, 3 draw the default material */
static __attribute__((noinline, cold)) int nm_mode(const uint32_t mode, const uint32_t s1, const uint32_t s2, const uint32_t s4) {
    uint32_t b[8] __attribute__((aligned(16)));
    if (nm_lag) nm_late();
    switch (mode) {
    case 0x80:
        if (!(s1 & 0x400)) func_00529C50(0.0f, 1.0f, 1.0f, *(volatile float *)(uintptr_t)0x00873E94u);
        else if (NM_W(s2 + 0x44) & 0x10)
            func_00529C50(0.0f, 0.0f, 1.0f, *(volatile float *)(uintptr_t)0x00873E94u);
        else func_00529C50(0.0f, 0.0f, 0.0f, *(volatile float *)(uintptr_t)0x00873E94u);
        break;
    case 0x10: func_00529DB0(NM_W(s4)); break;
    case 0x08: case 0x40: case 0x04: break;
    case 0x20: return 2;
    case 0x02: return 1;
    case 0x01: return NM_W(0x00873E88u) ? 0 : 3;
    default: return 0;
    }
    nm_gs(b, NM_W(N930), 0);
    NM_PK64(0x47, 0x00768CA8u);
    {   const uint32_t i = NM_W(G_I), p = NM_W(G_P);   /* the index word is read before the table */
        NM_W(G_I) = i + 1;
        const uint32_t q = TAB64 + (NM_W(0x00768C84u) << 3), e = p + (i << 4);
        NM_W(e + 0x18) = 0x4E; NM_W(e + 0x1C) = 0; NM_W(e + 0x10) = NM_W(q); NM_W(e + 0x14) = NM_W(q + 4);
    }
    nm_send();
    return 1;
}
/* flags 0x800: the two-layer material s3 */
static __attribute__((noinline, cold)) void nm_two(const uint32_t s3, const uint32_t s5, const uint32_t s0, float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19) {
    uint32_t b[8] __attribute__((aligned(16)));
    const uint32_t e24 = NM_W(0x00873E24u), n30 = NM_W(N930), m = NM_W(G_M), o = NM_W(G_O);
    const uint32_t x = ((e24 & ~(NM_W(s3 + 0x40) & 0x20)) | NM_W(s3 + 0x44) | n30) & m;
    const uint32_t y = ((NM_W(s3 + 0xB4) | (e24 & ~(NM_W(s3 + 0xB0) & 0x20))) | 0x200) & m;
    const uint32_t s2 = o | x, s1 = o | y;
    nm_gs(b, s2, s1);
    NM_W(N97C) = s2; NM_W(N980) = s1;
    if (s5) {
        dc_gp_lit(0, s3);
        dc_gp_lit(1, s3 + 0x70);
    } else if (s0 == 1) { func_00536390(s3); func_005363A0(s3 + 0x70); }
    else { func_005363C0(s3); func_005363D0(s3 + 0x70); }
    const uint32_t m1 = NM_W(s3 + 0x50), m2 = NM_W(s3 + 0xC0);
    NM_BLEND1(m1)
    switch (m2 & 0x7F00) {
    case 0x4000: case 0x1000: case 0x800: break;
    case 0x200: NM_W(N938) = NM_W(N938) | 5; break;
    case 0x2000: NM_W(N938) = NM_W(N938) | 2; NM_W(G_C90) = NM_W(G_T); break;
    case 0x400: NM_W(N938) = NM_W(N938) | 3; NM_W(G_C90) = NM_W(G_T); break;
    default: NM_W(N938) = NM_W(N938) | 1; break;
    }
    for (uint32_t k = 0, e = s3; k < 2; k++, e += 0x70) {
        const uint32_t w = NM_W(e + 0x48);
        nm_pk(0x42 + k, w & 0xFF, (w >> 16) & 0xFF);
        nm_pk(0x47 + k, NM_W(e + 0x3C), 0);
        NM_PK64(0x4E + k, TAB64 + ((uint32_t)!(NM_W(e + 0x40) & 0x10000u) << 3));
    }
    func_0052A450(s3 + 0x50, s3 + 0xC0, NM_F);
    nm_send();
}
/* func_00523BC0 (src/game/asm_c/state_update_00523BC0.cpp) with func_00520A90 and 0x536370 in place: light 0x89C914 (sent: 0x89C960; its colour factors at 0x8A41D0: 1, or
 * those at 0x89C688 without light), fog mode 0x89C91C (sent: 0x89C95C, only without light), the factors themselves (0x89C69C).  In 0x4E 95 an update, every other one a change of light */
static __attribute__((noinline)) void nm_state(nm_u *const n) {
    NM_BASE(l, N958);
    uint32_t v = n[n914];
    if (l[l960] != v) {
        NM_BASE(f, 0x0089C688u); nm_u *const d = (nm_u *)(uintptr_t)0x008A41D0u;
        uint32_t a = 0x3F800000u, b = a, c = a, e = a;
        if (!v) { a = f[0]; b = f[1]; c = f[2]; e = f[3]; }
        d[0] = a; d[1] = b; d[2] = c; d[3] = e;
        f[5] = 1;                                                 /* 0x89C69C */
        l[l960] = v;
    }
    if (!v && (v = n[n91C]) != l[l95C]) { func_00520B00(v); l[l95C] = n[n91C]; }
    if (NM_W(0x0089C69Cu)) { func_00536940(); NM_W(0x0089C69Cu) = 0; }
}
/* 0x89C940 at the end of a material */
static inline __attribute__((always_inline)) void nm_end(const nm_u *const g, nm_u *const n) {
    uint32_t v = 0;
    if (!g[g24]) v = NM_W(0x0089C8F0u) || (!n[n920] && g[g1C]);
    n[n940] = v;
}

uint32_t __wrap_func_0052AF30(NM_ARGS) {
    uint32_t b[8] __attribute__((aligned(16)));   /* the original's sp+0x80 */
    const uint32_t s4 = a0;
    uint32_t s0, s1, s2, s3, s5 = 0, s6 = 0;
    NM_BASE(g, G_T); NM_BASE(n, 0x0089C910u);
    g[gP] = PKT; g[gM] = 0xFFFFFFFFu; g[gI] = 0; g[gO] = 0; g[gT] = 0x0076B990u;
    if (__builtin_expect((NM_W(a0 + 0x34) & 0x1FF00000u) != 0, 0)) {
        func_00531770(a0, a1, a2, a3, t0, t1, t2, t3);
        s3 = 0x008728C0u; s0 = 1;
    } else { s3 = NM_W(s4 + 0x1C); s0 = NM_W(s4 + 0x38); }
    s2 = NM_W(s3 + 4);
    nm_ahead(s2);
    {   const uint32_t v1 = NM_W(s2 + 0x40);
        s1 = NM_W(s3);
        if (v1 & 0x10) return 0;
        if (v1 & 8) n[n914] = 1; else s5 = n[n914];
        if (v1 & 0x40000000u) s0 = 1;
        if (!s0 && NM_W(s4) == NM_W(s4 + 4)) { if (__builtin_expect(nm_lag != 0, 0)) nm_late(); return 1; }
        if (NM_W(s2 + 0x44) & 0x40) n[n920] = 1;
        if (v1 & 1) NM_W(0x0089C8F0u) = 1;
        if ((v1 & 0x1000000u) && !n[n914] && !n[n910]) n[n91C] = 1;
    }
    n[n938] = NM_W(0x0089C6A0u + (n[n91C] << 5)) << 8;
    {   const uint32_t mode = (uint8_t)n[n924];
        if (__builtin_expect(mode != 0, 0)) {
            const int k = nm_mode(mode, s1, s2, s4);
            if (k == 1) return 1;
            if (k == 2) s6 = 1;
            if (k == 3) { n[n914] = 1; s2 = 0x0076B650u; s1 = 0x400; s0 = 1; }
        }
    }
    if (s1 & 0x400) nm_tex_ahead(s2);
    {   NM_BASE(l, N958);                                         /* func_0052C090: the Z write state */
        const uint32_t w = NM_W(0x0089C8F4u) ? 2u : NM_W(0x0089C8F0u) ? 0u : 1u;
        if (l[l958] != w) { func_00536420(w); l[l958] = w; }
    }
    nm_state(n);
    nm_lag = 0;                                                   /* this material's colours go out */
    if (__builtin_expect(s1 & 0x400, 1)) {
        {   NM_BASE(l, N958);
            const uint32_t c = ((NM_W(0x00873E24u) & ~(NM_W(s2 + 0x40) & 0x20)) | NM_W(s2 + 0x44) | n[n930]) & g[gM];
            s1 = g[gO] | c;
            if (s1 != l[l97C]) { nm_gs(b, s1, 0); l[l97C] = s1; l[l980] = 0; }
        }
        if (__builtin_expect(s5, 0)) dc_gp_lit(0, s2);
        else if (s0) func_00536390(s2);
        else func_005363C0(s2);
#ifndef GP_NO_REC
        nm_regs(s2);
        if (s1 & 0x10) {
            const uint32_t m = NM_W(s2 + 0x50) & 0x7F00;
            NM_BLEND1(m)
            nx_tex(s2 + 0x50, 1);
        }
#else
        const uint32_t i = g[gI], lo = nm_three(g, s2, i);
        if (s1 & 0x10) {
            const uint32_t m = NM_W(s2 + 0x50) & 0x7F00;
            NM_BLEND1(m)
            func_0052AAC0(s2 + 0x50, i + 2, 0x4E, lo, i + 1, t1, t2, t3, NM_F);
        }
        nm_send();
#endif
    } else if (s1 & 0x800) nm_two(NM_W(s3 + 4), s5, s0, NM_F);
    nm_end(g, n);
    if (__builtin_expect(s6, 0)) nm_gs(b, 0, 0);
    return 1;
}

/* func_005246B0 (obj): block = obj+0x1C, m = block+4, forced = obj+0x38 or m+0x40 & 0x40000000. m+0x40 & 0x10: returns 0; not forced and
 * obj+0 == obj+4: 1. Flags 0x800: func_00524A50 (two layers). Else the state word (written on a change), the colours (forced: 0x536390, else
 * 0x5363C0), packet {0x42, 0x47, 0x4E} at 0x89C9C0, with state bit 0x10 the texture func_005242A0 and the blend mode; sent.
 * Inlined besides the above, in both: func_00523BC0 (nm_state); in 0x52AF30 func_0052C090; here func_00523C60 (0x536420 (0 / 1) when the Z write state 0x89C958 changes). */
#define PKT2   0x0089C9C0u
uint32_t __wrap_func_005246B0(NM_ARGS) {
    uint32_t b[8] __attribute__((aligned(16)));   /* the original's sp+0x50 */
    (void)a1; (void)a2; (void)a3; (void)t0; (void)t1; (void)t2; (void)t3;
    NM_BASE(g, G_T); NM_BASE(n, 0x0089C910u); NM_BASE(l, N958);
    g[gI] = 0; g[gP] = PKT2;
    const uint32_t bl = NM_W(a0 + 0x1C), m = NM_W(bl + 4);
    nm_ahead(m);
    const uint32_t fl = NM_W(bl), m40 = NM_W(m + 0x40);
    if (m40 & 0x10) return 0;
    if (m40 & 8) n[n914] = 1;
    const uint32_t forced = NM_W(a0 + 0x38) | (m40 & 0x40000000u);
    if (!forced && NM_W(a0) == NM_W(a0 + 4)) { if (__builtin_expect(nm_lag != 0, 0)) nm_late(); return 1; }
    if (!(fl & 0x800)) nm_tex_ahead(m);
    if (NM_W(m + 0x44) & 0x40) n[n920] = 1;
    if (m40 & 1) NM_W(0x0089C8F0u) = 1;
    if (m40 & 0x1000000u) n[n91C] = 1;
    n[n938] = NM_W(0x0089C6A0u + (n[n91C] << 5)) << 8;
    if (NM_W(0x0089C8F0u)) { if (l[l958]) { func_00536420(0); l[l958] = 0; } }
    else if (l[l958] != 1) { func_00536420(1); l[l958] = 1; }
    nm_state(n);
    nm_lag = 0;                                                   /* (two layers: both layers' too) */
    if (__builtin_expect(fl & 0x800, 0)) { func_00524A50(a0, NM_F); return 1; }
    const uint32_t c = (NM_W(0x00873E24u) & ~(m40 & 0x20)) | NM_W(m + 0x44) | n[n930];
    if (c != l[l97C]) { nm_gs(b, c, 0); l[l97C] = c; l[l980] = 0; }
    if (forced) func_00536390(m); else func_005363C0(m);
#ifndef GP_NO_REC
    nm_regs(m);
#else
    nm_three(g, m, g[gI]);
#endif
    if (c & 0x10) {
#ifndef GP_NO_REC
        nx_tex(m + 0x50, 0);
#else
        func_005242A0(m + 0x50);
#endif
        const uint32_t k = NM_W(m + 0x50) & 0x7F00, bit = k == 0x2000 ? 8 : k == 0x400 ? 0x10 : 0;
        if (bit) { n[n938] |= bit; NM_W(G_C90) = 0x0076B530u; }
    }
    nm_end(g, n);
#ifdef GP_NO_REC
    nm_send_to(PKT2);
#endif
    return 1;
}

/* ---- TEST and ZBUF of both contexts, set by the game's draw modes (0xDE2A0 .. 0xDE480, 0x3CAAA0, NeParticle_Model) ----
 * func_00528130 (depth test): its two bits of the TEST word at 0x768CA8; func_00527F50 (alpha test on, how, reference, what where it fails): the 14 bits below; func_00527EB0 (i): ZBUF, i the
 * place of its value in the table at 0x768C88.  Each: two registers of one value, a packet at 0x89EB00, sent.  About 90 an update in 0x4E. */
#define PKT3   0x0089EB00u
static __attribute__((noinline)) uint32_t nm_pair(uint32_t k, uint32_t a) {   /* a: where the value is */
    nm_u *const w = (nm_u *)(uintptr_t)0x00873E40u;               /* pointer and index of this packet, words of its own */
    const uint32_t lo = NM_W(a), hi = NM_W(a + 4), r = k == GP_K_TEST ? 0x47 : 0x4E;
    w[0] = PKT3; w[1] = 2;
#ifndef GP_NO_REC
    dc_gp_begin();
    dc_gp_put(k, r, lo, hi);
    dc_gp_put(k + (GP_K_TEST2 - GP_K_TEST), r + 1, lo, hi);
#else
    nm_u *const t = (nm_u *)(uintptr_t)PKT3;
    t[0] = 0x8002u; t[1] = 0x10000000u; t[2] = 0xE; t[3] = 0;
    for (uint32_t i = 0; i < 2; i++) { nm_u *const e = t + 4 + 4 * i; e[0] = lo; e[1] = hi; e[2] = r + i; e[3] = 0; }
    func_00538210(PKT3);
#endif
    return 0;
}
#define NM_TEST (*(volatile uint16_t *)(uintptr_t)0x00768CA8u)
#define NM_TEST2 (*(volatile uint8_t *)(uintptr_t)0x00768CAAu)
uint32_t __wrap_func_00528130(uint32_t a0) {
    NM_TEST2 = (NM_TEST2 & ~6u) | (a0 & 3) << 1;
    return nm_pair(GP_K_TEST, 0x00768CA8u);
}
uint32_t __wrap_func_00527F50(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    NM_TEST = (NM_TEST & 0xC000u) | (a0 & 1) | (a1 & 7) << 1 | (a2 & 0xFF) << 4 | (a3 & 3) << 12;
    return nm_pair(GP_K_TEST, 0x00768CA8u);
}
uint32_t __wrap_func_00527EB0(uint32_t a0) {
    NM_W(0x00768C84u) = a0;
    return nm_pair(GP_K_ZBUF, TAB64 + (a0 << 3));
}

/* ---- the next mesh set of a list whose material is that of the last drawn one but for the texture (dc_meshcull.c mc_again) ----
 * More than half of a stage's mesh sets.  Everything 0x52AF30 / 0x5246B0 works out and sends for it is there already (state words, colours, registers): only the
 * texture's part is made.  alike: m, q: material blocks (0x70 bytes) of table entries with 0x400.  Compared at run time, a material may move: all words but the wrap mode, the
 * texture's number, its u v offset, LOD words and clamp region (+0x54..0x6F), which 0x5242A0 / 0x52AAC0 read again, and but for bit 0 of +0x40 (both sides), which dc_nm_texture
 * sets again.  prelit: the program takes its colours from the vertices (d8dd38e2, c7a466da, 6acba9e3, c515657b: none reads 0x1F0-0x1F2 for a batch): the material's own
 * (+0x00..0x2F) may differ too,
 * where the light is off (+0x40 bit 3, all course models': with it 0x52AF30 may send them in the other form, dc_gp_lit). */
uint32_t dc_nm_alike(uint32_t m, uint32_t q, uint32_t prelit) {
    const nm_u *a = (const nm_u *)(uintptr_t)m, *b = (const nm_u *)(uintptr_t)q;
    if (m == q) return 1;
    __builtin_prefetch(b + 8); if (!prelit) __builtin_prefetch(b);
    if (((a[16] ^ b[16]) & ~1u) | (a[17] ^ b[17]) | (a[18] ^ b[18]) | (a[19] ^ b[19]) | (a[20] ^ b[20])) return 0;
    if ((a[12] ^ b[12]) | (a[13] ^ b[13]) | (a[14] ^ b[14]) | (a[15] ^ b[15])) return 0;
    if (prelit && (b[16] & 8)) { nm_lag = q; return 1; }
    for (uint32_t i = 3; i; i--, a += 4, b += 4) if ((a[0] ^ b[0]) | (a[1] ^ b[1]) | (a[2] ^ b[2]) | (a[3] ^ b[3])) return 0;
    return 1;
}
#ifndef GP_NO_REC
/* flags: 0x52AF30's, else 0x5246B0's.  1: nothing but registers went out; 0: the u v offset or the side too (the texture of the set before was not to be had) */
uint32_t dc_nm_texture(uint32_t q, uint32_t flags) {
    uint32_t turn = 0;
    {   const uint32_t s = NM_W(q + 0x40) & 1 ? 1u : flags ? NM_W(0x0089C8B0u) : 0u;   /* 0x89C8F0: the reset's (dc_meshcull.c), or both sides */
        if (NM_W(0x0089C8F0u) != s) {
            NM_BASE(l, N958);
            const uint32_t w = flags && NM_W(0x0089C8F4u) ? 2u : s ? 0u : 1u;
            NM_W(0x0089C8F0u) = s; turn = 1;
            if (l[l958] != w) { func_00536420(w); l[l958] = w; }
        }
    }
    const uint32_t tex = NM_W(N97C) & 0x10;                         /* the state word: a texture */
    if (!(tex | turn)) return 1;
    const uint32_t u = NM_W(0x0089C974u), v = NM_W(0x0089C978u);
    if (tex) { dc_gp_begin(); nx_tex(q + 0x50, flags != 0); }
    {   NM_BASE(g, G_T); NM_BASE(n, 0x0089C910u);                 /* 0x873D24 is the texture part's: 0x89C940 with it, and the program's bit that the kick adds for it */
        nm_end(g, n);
        if (!n[n940]) NM_W(0x0089C934u) &= ~0x2000u;
    }
    return !((NM_W(0x0089C974u) ^ u) | (NM_W(0x0089C978u) ^ v) | turn);
}
#endif
