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

#define NM_W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define NM_U8(a) (*(volatile uint8_t *)(uintptr_t)(a))
#define NM_A(p) ((uint32_t)(uintptr_t)(p))
#define NM_ARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, \
    float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define NM_F f12, f13, f14, f15, f16, f17, f18, f19

uint32_t func_00531770(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_00529DB0(uint32_t);
uint32_t func_00529C50(float, float, float, float);
uint32_t func_0052C090(void);
uint32_t func_00523BC0(void);
uint32_t func_00536390(uint32_t);
uint32_t func_005363A0(uint32_t);
uint32_t func_005363B0(void);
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
#define N97C   0x0089C97Cu
#define N980   0x0089C980u
#define TAB64  0x00768C88u   /* u64 [2]: the 0x4E entry values */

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
    const uint32_t n = NM_W(G_I);
    uint32_t p = 0;
    if (!(0x100u < (n << 4) + 16u)) {
        NM_W(pkt) = n | 0x8000u; NM_W(pkt + 4) = (uint32_t)((int32_t)n >> 31) | 0x10000000u;
        NM_W(pkt + 8) = 0xE; NM_W(pkt + 0xC) = 0;
        p = pkt;
    }
    NM_W(G_P) = p;
    func_00538210(p);
}
#define nm_send() nm_send_to(PKT)
/* func_005363E0 (b, x, y) + func_00536410 (b) */
static __attribute__((noinline)) void nm_gs(uint32_t *b, uint32_t x, uint32_t y) {
    b[0] = 0x8001u; b[1] = 0x10000000u; b[2] = 0xE; b[3] = 0;
    b[5] = y; b[4] = x; b[6] = 0x1B; b[7] = 0;
    func_00536410(NM_A(b));
}
static inline __attribute__((always_inline)) void nm_lit(uint32_t v) {   /* the translation moved to +0x10 */
    NM_W(v + 0x10) = NM_W(v); NM_W(v + 0x14) = NM_W(v + 4); NM_W(v + 0x18) = NM_W(v + 8);
    NM_W(v) = 0; NM_W(v + 4) = 0; NM_W(v + 8) = 0;
}
#define NM_BLEND1(x) { const uint32_t m_ = (x) & 0x7F00;                                                         \
        if (m_ == 0x2000) { NM_W(N938) = NM_W(N938) | 8; NM_W(G_C90) = NM_W(G_T); }                                \
        else if (m_ == 0x400) { NM_W(N938) = NM_W(N938) | 0x10; NM_W(G_C90) = NM_W(G_T); } }

uint32_t __wrap_func_0052AF30(NM_ARGS) {
    uint32_t b[8] __attribute__((aligned(16)));   /* the original's sp+0x80 */
    const uint32_t s4 = a0;
    uint32_t s0, s1, s2, s3, s5 = 0, s6 = 0;
    NM_W(G_P) = PKT; NM_W(G_M) = 0xFFFFFFFFu; NM_W(G_I) = 0; NM_W(G_O) = 0; NM_W(G_T) = 0x0076B990u;
    if (NM_W(a0 + 0x34) & 0x1FF00000u) {
        func_00531770(a0, a1, a2, a3, t0, t1, t2, t3);
        s3 = 0x008728C0u; s0 = 1;
    } else { s3 = NM_W(s4 + 0x1C); s0 = NM_W(s4 + 0x38); }
    s2 = NM_W(s3 + 4);
    nm_ahead(s2);
    {   const uint32_t v1 = NM_W(s2 + 0x40);
        s1 = NM_W(s3);
        if (v1 & 0x10) return 0;
        if (v1 & 8) NM_W(N914) = 1; else s5 = NM_W(N914);
    }
    if (NM_W(s2 + 0x40) & 0x40000000u) s0 = 1;
    if (!s0 && NM_W(s4) == NM_W(s4 + 4)) return 1;
    NM_W(N938) = 0;
    if (NM_W(s2 + 0x44) & 0x40) NM_W(0x0089C920u) = 1;
    if (NM_W(s2 + 0x40) & 1) NM_W(0x0089C8F0u) = 1;
    if ((NM_W(s2 + 0x40) & 0x1000000u) && !NM_W(N914) && !NM_W(0x0089C910u)) NM_W(0x0089C91Cu) = 1;
    {   const uint32_t k = NM_W(0x0089C91Cu), o = NM_W(N938), mode = NM_U8(0x0089C924u);
        NM_W(N938) = o | NM_W(0x0089C6A0u + (k << 5)) << 8;
        if (mode) {
            int fl = 0;
            switch (mode) {
            case 0x80:
                if (!(s1 & 0x400)) func_00529C50(0.0f, 1.0f, 1.0f, *(volatile float *)(uintptr_t)0x00873E94u);
                else if (NM_W(s2 + 0x44) & 0x10)
                    func_00529C50(0.0f, 0.0f, 1.0f, *(volatile float *)(uintptr_t)0x00873E94u);
                else func_00529C50(0.0f, 0.0f, 0.0f, *(volatile float *)(uintptr_t)0x00873E94u);
                fl = 1; break;
            case 0x10: func_00529DB0(NM_W(s4)); fl = 1; break;
            case 0x08: case 0x40: case 0x04: fl = 1; break;
            case 0x20: s6 = 1; break;
            case 0x02: return 1;
            case 0x01:
                if (!NM_W(0x00873E88u)) { NM_W(N914) = 1; s2 = 0x0076B650u; s1 = 0x400; s0 = 1; }
                break;
            default: break;
            }
            if (fl) {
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
        }
    }
    if (s1 & 0x400) nm_tex_ahead(s2);
    func_0052C090();
    func_00523BC0();
    if (s1 & 0x400) {
        {   const uint32_t c = ((NM_W(0x00873E24u) & ~(NM_W(s2 + 0x40) & 0x20)) | NM_W(s2 + 0x44) | NM_W(N930)) & NM_W(G_M);
            const uint32_t old = NM_W(N97C);
            s1 = NM_W(G_O) | c;
            if (s1 != old) { nm_gs(b, s1, 0); NM_W(N97C) = s1; NM_W(N980) = 0; }
        }
        if (s5 || s0) {
            func_00536390(s2);
            const uint32_t v = func_005363B0();
            if (s5) nm_lit(v);
        } else func_005363C0(s2);
        const uint32_t i0 = NM_W(G_I);
        {   const uint32_t x = NM_W(s2 + 0x48); nm_pk(0x42, x & 0xFF, (x >> 16) & 0xFF); }
        nm_pk(0x47, NM_W(s2 + 0x3C), 0);
        const uint32_t sel = !(NM_W(s2 + 0x40) & 0x10000u), i2 = NM_W(G_I);
        NM_PK64(0x4E, TAB64 + (sel << 3));
        if (s1 & 0x10) {
            const uint32_t m = NM_W(s2 + 0x50) & 0x7F00;
            NM_BLEND1(m)
            func_0052AAC0(s2 + 0x50, i2, 0x4E, NM_W(TAB64 + (sel << 3)), i0 + 1, t1, t2, t3, NM_F);
        }
        nm_send();
    } else if (s1 & 0x800) {
        s3 = NM_W(s3 + 4);
        const uint32_t e24 = NM_W(0x00873E24u), n930 = NM_W(N930), m = NM_W(G_M), o = NM_W(G_O);
        const uint32_t x = ((e24 & ~(NM_W(s3 + 0x40) & 0x20)) | NM_W(s3 + 0x44) | n930) & m;
        const uint32_t y = ((NM_W(s3 + 0xB4) | (e24 & ~(NM_W(s3 + 0xB0) & 0x20))) | 0x200) & m;
        s2 = o | x; s1 = o | y;
        nm_gs(b, s2, s1);
        NM_W(N97C) = s2; NM_W(N980) = s1;
        if (s5) {
            func_00536390(s3);
            nm_lit(func_005363B0());
            func_005363A0(s3 + 0x70);
            nm_lit(func_005363B0());
        } else if (s0 == 1) { func_00536390(s3); func_005363A0(s3 + 0x70); }
        else { func_005363C0(s3); func_005363D0(s3 + 0x70); }
        const uint32_t m1 = NM_W(s3 + 0x50);
        s0 = NM_W(s3 + 0xC0);
        NM_BLEND1(m1)
        switch (s0 & 0x7F00) {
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
    {   const uint32_t d24 = NM_W(0x00873D24u);
        NM_W(0x0089C940u) = 0;
        if (!d24) {
            if (NM_W(0x0089C8F0u)) NM_W(0x0089C940u) = 1;
            else if (!NM_W(0x0089C920u) && NM_W(0x00873D1Cu)) NM_W(0x0089C940u) = 1;
        }
    }
    if (s6) nm_gs(b, 0, 0);
    return 1;
}

/* func_005246B0 (obj): block = obj+0x1C, m = block+4, forced = obj+0x38 or m+0x40 & 0x40000000. m+0x40 & 0x10: returns 0; not forced and
 * obj+0 == obj+4: 1. Flags 0x800: func_00524A50 (two layers). Else the state word (written on a change), the colours (forced: 0x536390, else
 * 0x5363C0), packet {0x42, 0x47, 0x4E} at 0x89C9C0, with state bit 0x10 the texture func_005242A0 and the blend mode; sent.
 * Inlined besides the above: func_00523C60 (0x536420 (0 / 1) when the Z write state 0x89C958 changes). */
#define PKT2   0x0089C9C0u
#define N958   0x0089C958u
uint32_t __wrap_func_005246B0(NM_ARGS) {
    uint32_t b[8] __attribute__((aligned(16)));   /* the original's sp+0x50 */
    (void)a1; (void)a2; (void)a3; (void)t0; (void)t1; (void)t2; (void)t3;
    NM_W(G_I) = 0; NM_W(G_P) = PKT2;
    const uint32_t bl = NM_W(a0 + 0x1C), m = NM_W(bl + 4);
    nm_ahead(m);
    const uint32_t fl = NM_W(bl), m40 = NM_W(m + 0x40);
    if (m40 & 0x10) return 0;
    if (m40 & 8) NM_W(N914) = 1;
    const uint32_t forced = NM_W(a0 + 0x38) | (m40 & 0x40000000u);
    if (!forced && NM_W(a0) == NM_W(a0 + 4)) return 1;
    if (!(fl & 0x800)) nm_tex_ahead(m);
    if (NM_W(m + 0x44) & 0x40) NM_W(0x0089C920u) = 1;
    if (m40 & 1) NM_W(0x0089C8F0u) = 1;
    if (m40 & 0x1000000u) NM_W(0x0089C91Cu) = 1;
    NM_W(N938) = NM_W(0x0089C6A0u + (NM_W(0x0089C91Cu) << 5)) << 8;
    if (NM_W(0x0089C8F0u)) { if (NM_W(N958)) { func_00536420(0); NM_W(N958) = 0; } }
    else if (NM_W(N958) != 1) { func_00536420(1); NM_W(N958) = 1; }
    func_00523BC0();
    if (fl & 0x800) { func_00524A50(a0, NM_F); return 1; }
    const uint32_t c = (NM_W(0x00873E24u) & ~(NM_W(m + 0x40) & 0x20)) | NM_W(m + 0x44) | NM_W(N930);
    if (c != NM_W(N97C)) { nm_gs(b, c, 0); NM_W(N97C) = c; NM_W(N980) = 0; }
    if (forced) func_00536390(m); else func_005363C0(m);
    {   const uint32_t i = NM_W(G_I), e = NM_W(G_P) + (i << 4), x = NM_W(m + 0x48), y = NM_W(m + 0x3C);
        const uint32_t q = TAB64 + ((uint32_t)!(NM_W(m + 0x40) & 0x10000u) << 3);
        NM_W(e + 0x10) = x & 0xFF; NM_W(e + 0x14) = (x >> 16) & 0xFF; NM_W(e + 0x18) = 0x42; NM_W(e + 0x1C) = 0;
        NM_W(e + 0x20) = y; NM_W(e + 0x24) = 0; NM_W(e + 0x28) = 0x47; NM_W(e + 0x2C) = 0;
        NM_W(e + 0x30) = NM_W(q); NM_W(e + 0x34) = NM_W(q + 4); NM_W(e + 0x38) = 0x4E; NM_W(e + 0x3C) = 0;
        NM_W(G_I) = i + 3;
    }
    if (c & 0x10) {
        func_005242A0(m + 0x50);
        const uint32_t k = NM_W(m + 0x50) & 0x7F00, bit = k == 0x2000 ? 8 : k == 0x400 ? 0x10 : 0;
        if (bit) { NM_W(N938) = NM_W(N938) | bit; NM_W(G_C90) = 0x0076B530u; }
    }
    {   uint32_t v = 0;
        if (!NM_W(0x00873D24u)) v = NM_W(0x0089C8F0u) || (!NM_W(0x0089C920u) && NM_W(0x00873D1Cu));
        NM_W(0x0089C940u) = v;
    }
    nm_send_to(PKT2);
    return 1;
}
