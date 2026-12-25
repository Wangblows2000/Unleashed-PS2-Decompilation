/* Native, exact replacement of the Havok animation sample-and-combine 0x543FF0 (asm fallback; ld --wrap, Makefile
 * GAME_WRAPS). Same contract as src/platform/dc_csdfast.c: the same memory writes, the same calls in the same order
 * with the arguments the translation passes (register values it still holds included), the same v0. Host test
 * tests/asm_c/test_hkasample.sh against bin2asm + mips2c of the original.
 *
 * func_00543FF0 (ctl set a0, pose a1 (a2 entries of 48 bytes: translation, rotation, scale), a2 bones, a3, t0 byte flag):
 *   per-bone weights (hkArray at the frame, storage from the stack allocator *0x872F58: +0xC cur, +0x14 last block,
 *   +0x18 end, vtable +0x1C alloc / +0x20 free); pose and weights zeroed; two passes (s2 = 0 blend, 1 additive) over the
 *   controls (+0x10 array, +0x14 count): control +0xC * +0x2C >= 2^-23, binding +0x1C with pass byte +0xC == s2:
 *   buffer of 48 * anim+0x10 bytes, 0x543B80, anim vcall +0x14 (buf, a3, time +8) or with the flag +0x18 (n + 1, buf,
 *   a3), block {buf, n, bones, weight +0xC, +0x10, binding+4} to 0x5432C0 (pass 0, with the weights) or 0x5436F0;
 *   buffer freed. After pass 0: bones whose weight <= ctl+0x20 (> 0) take the rest from the reference pose
 *   (ctl+0x1C -> +0x14; rotation sign by the dot product), then 0x54D3C0 normalises. Weights storage freed (0x552AF0
 *   when it was reallocated by 0x5483E0). Monitor-stream timers (*0x872F68: +4 cur, +0xC end) use mfc0 $25, a trap in
 *   the translation (fatal); the native writes the same words and traps the same way.
 * Float ops in the translation's order (product rounded, then the sum; -ffp-contract=off for this object).
 * g97 night PROF: 1.06 ms/frame (0.6 % of the CPU) self time. */
#include <stdint.h>

#define HS_W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define HS_F(a) (*(volatile float *)(uintptr_t)(a))
#define HS_A(p) ((uint32_t)(uintptr_t)(p))
#define HS_HI(x) ((uint32_t)((int32_t)(x) >> 31))
#define HS_ARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, \
    float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define HS_T t0, t1, t2, t3
#define HS_FR f13, f14, f15, f16, f17, f18, f19
#define HS_AL 0x00872F58u   /* stack allocator */
#define HS_MON 0x00872F68u  /* monitor stream */
typedef uint32_t (*hs_fn16)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                            float, float, float, float, float, float, float, float);
typedef struct { volatile uint32_t key; void *volatile fn; } hs_ic_t;
void *dc_ic_miss(hs_ic_t *ic, uint32_t addr);
void *dc_ic_miss_w(hs_ic_t *ic, uint32_t addr, uint32_t hi_a1, uint32_t hi_a2, uint32_t hi_a3);
extern volatile uint32_t dc_mips_argsp;
void mips_trap_insn(const char *insn, const char *fn);
uint32_t func_00543B80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_005432C0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_005436F0(uint32_t, uint32_t);
uint32_t func_0054D3C0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_005483E0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                       float, float, float, float, float, float, float, float);
uint32_t func_00552AF0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                       float, float, float, float, float, float, float, float);
static inline __attribute__((always_inline)) void *hs_ic(hs_ic_t *ic, uint32_t a) {
    if (__builtin_expect((int32_t)(a << 1 | a) < 0, 1)) return (void *)(uintptr_t)a;   /* the linked function itself (dc_mips_rt.c) */
    const uint32_t k1 = ic->key; void *f = ic->fn; const uint32_t k2 = ic->key;
    return __builtin_expect(k1 == a && k2 == a && a != 0, 1) ? f : dc_ic_miss(ic, a);
}
static inline __attribute__((always_inline)) void *hs_ic_w(hs_ic_t *ic, uint32_t a, uint32_t h2) {
    const uint32_t k1 = ic->key; void *f = ic->fn; const uint32_t k2 = ic->key;
    return __builtin_expect(k1 == a && k2 == a && a != 0, 1) ? f : dc_ic_miss_w(ic, a, 0, h2, 0);
}
/* monitor-stream timer: {name, mfc0 $25, mfc0 $25 [, name2]}; the translation traps at the first mfc0 */
static __attribute__((noinline)) uint32_t hs_mon(uint32_t n0, uint32_t n1) {
    const uint32_t m = HS_W(HS_MON);
    if (!(HS_W(m + 4) < HS_W(m + 0xC))) return 0;
    const uint32_t c = HS_W(m + 4);
    HS_W(c) = n0;
    if (n1) HS_W(c + 0xC) = n1;
    mips_trap_insn("mfc0", "func_00543FF0");
    return 1;
}
static hs_ic_t hs_ic_al0, hs_ic_al1, hs_ic_s14, hs_ic_s18, hs_ic_fr1, hs_ic_fr0;

uint32_t __wrap_func_00543FF0(HS_ARGS) {
    const uint32_t s5 = a0, s4 = a1, s3 = a2, fp = a3;
    const uint32_t flag = t0 & 0xFF;
    float rf12 = f12;
    uint32_t v0 = 0, ra2, ra3;
    /* the original frame's 0xB0 block and 0xD0 array {data, size, capacity | 0x80000000 (not owned), base} */
    struct { uint32_t blk[8]; uint32_t arr[4]; } fr __attribute__((aligned(16)));
    hs_mon(0x0076D298u, 0x0076D2A8u);
    fr.arr[0] = 0; fr.arr[1] = 0; fr.arr[2] = 0x80000000u;
    {   const uint32_t al = HS_W(HS_AL), sz = ((s3 << 2) + 0x10) & ~0xFu;
        ra3 = HS_W(al + 0xC);
        const uint32_t end = HS_W(al + 0x18);
        ra2 = ra3 + sz;
        if (end < ra2) {
            dc_mips_argsp = HS_A(&fr);
            v0 = ((hs_fn16)hs_ic(&hs_ic_al0, HS_W(HS_W(al) + 0x1C)))(al, sz, ra2, ra3, HS_T, rf12, HS_FR);
            ra3 = v0;
        } else HS_W(al + 0xC) = ra2;
    }
    fr.arr[0] = ra3; fr.arr[2] = s3 | 0x80000000u; fr.arr[3] = ra3;
    {   const uint32_t cap = fr.arr[2] & 0x3FFFFFFFu;
        if ((int32_t)cap < (int32_t)s3) {   /* hkArray reserve (unreachable while the capacity is the bone count) */
            uint32_t n = cap << 1;
            if (!((int32_t)s3 < (int32_t)n)) n = s3;
            ra2 = 4;
            dc_mips_argsp = HS_A(&fr);
            v0 = func_005483E0(HS_A(fr.arr), n, 4, ra3, HS_T, rf12, HS_FR);
        }
    }
    fr.arr[1] = s3;
    for (uint32_t i = 0; i < s3; i++) {
        const uint32_t o = s4 + i * 48;
        HS_W(o + 0xC) = 0; HS_W(o + 0x8) = 0; HS_W(o + 0x4) = 0; HS_W(o + 0x0) = 0;
        HS_W(o + 0x1C) = 0; HS_W(o + 0x18) = 0; HS_W(o + 0x14) = 0; HS_W(o + 0x10) = 0;
        HS_W(o + 0x2C) = 0; HS_W(o + 0x28) = 0; HS_W(o + 0x24) = 0; HS_W(o + 0x20) = 0;
        HS_W(fr.arr[0] + (i << 2)) = 0;
    }
    for (uint32_t s2 = 0; s2 < 2; s2++) {
        for (int32_t s7 = 0; s7 < (int32_t)HS_W(s5 + 0x14); s7++) {
            const uint32_t s1 = HS_W(HS_W(s5 + 0x10) + ((uint32_t)s7 << 2));
            if (s7 + 2 < (int32_t)HS_W(s5 + 0x14)) {   /* most controls have no weight: two lines read of each, out of the cache */
                __builtin_prefetch((const void *)(uintptr_t)HS_W(HS_W(s5 + 0x10) + ((uint32_t)s7 << 2) + 8));
                __builtin_prefetch((const void *)(uintptr_t)(HS_W(HS_W(s5 + 0x10) + ((uint32_t)s7 << 2) + 4) + 0x20));
            }
            if (HS_F(s1 + 0xC) * HS_F(s1 + 0x2C) < 0x1p-23f) continue;   /* 0x34000000 */
            const uint32_t s6 = HS_W(s1 + 0x1C);
            if (!s6) continue;
            if ((int32_t)*(volatile int8_t *)(uintptr_t)(s6 + 0xC) != (int32_t)s2) continue;
            const uint32_t s0 = HS_W(s6);
            uint32_t buf;
            {   const uint32_t al = HS_W(HS_AL);
                ra3 = HS_W(s0 + 0x10);
                const uint32_t cur = HS_W(al + 0xC), end = HS_W(al + 0x18), sz = (ra3 * 48 + 0x10) & ~0xFu;
                ra2 = cur + sz;
                if (end < ra2) {
                    dc_mips_argsp = HS_A(&fr);
                    buf = ((hs_fn16)hs_ic(&hs_ic_al1, HS_W(HS_W(al) + 0x1C)))(al, sz, ra2, ra3, HS_T, rf12, HS_FR);
                } else { HS_W(al + 0xC) = ra2; buf = cur; }
            }
            hs_mon(0x0076D2B0u, 0);
            {   const uint32_t c1 = HS_W(s1 + 0x10);
                ra3 = HS_W(s0 + 0x10);
                ra2 = s3;
                fr.blk[1] = func_00543B80(HS_W(s6 + 4), c1, s3, ra3);
            }
            const uint32_t vt = HS_W(s0);
            rf12 = HS_F(s1 + 8);
            dc_mips_argsp = HS_A(&fr);
            if (flag) {
                ra2 = buf; ra3 = fp;
                ((hs_fn16)hs_ic(&hs_ic_s18, HS_W(vt + 0x18)))(s0, fr.blk[1] + 1, buf, fp, HS_T, rf12, HS_FR);
            } else {
                ra2 = fp;
                ((hs_fn16)hs_ic(&hs_ic_s14, HS_W(vt + 0x14)))(s0, buf, fp, ra3, HS_T, rf12, HS_FR);
            }
            hs_mon(0x0076D2C0u, 0);
            fr.blk[0] = buf; fr.blk[2] = s3; fr.blk[3] = HS_W(s1 + 0xC); fr.blk[4] = HS_W(s1 + 0x10);
            fr.blk[5] = v0 = HS_W(s6 + 4);
            if (!s2) { ra2 = fr.arr[0]; func_005432C0(HS_A(fr.blk), s4, ra2, ra3, t0, t1); }
            else func_005436F0(HS_A(fr.blk), s4);
            {   const uint32_t al = HS_W(HS_AL);
                HS_W(al + 0xC) = buf;
                if (buf == HS_W(al + 0x14)) {
                    dc_mips_argsp = HS_A(&fr);
                    v0 = ((hs_fn16)hs_ic_w(&hs_ic_fr1, HS_W(HS_W(al) + 0x20), HS_HI(ra2)))(al, buf, ra2, ra3, HS_T, rf12,
                                                                                         HS_FR);
                }
            }
        }
        if (s2) continue;
        hs_mon(0x0076D2D0u, 0);
        if (!(HS_F(s5 + 0x20) <= 0.0f)) {
            for (uint32_t i = 0; i < s3; i++) {
                const uint32_t wa = fr.arr[0] + (i << 2);
                float f1 = HS_F(s5 + 0x20);
                const float w = HS_F(wa);
                if (!(w <= f1)) continue;
                const uint32_t o = s4 + i * 48, r = HS_W(HS_W(s5 + 0x1C) + 0x14) + i * 48;
                f1 = f1 - w;
#define HS_ADD(k, s) { const float x = HS_F(o + (k)), y = HS_F(r + (k)); const float p = (s) * y; HS_F(o + (k)) = x + p; }
                HS_ADD(0x0, f1) HS_ADD(0x4, f1) HS_ADD(0x8, f1) HS_ADD(0xC, f1)
                HS_ADD(0x20, f1) HS_ADD(0x24, f1) HS_ADD(0x28, f1) HS_ADD(0x2C, f1)
                {   const float o4 = HS_F(o + 0x10), r4 = HS_F(r + 0x10), o6 = HS_F(o + 0x18), r6 = HS_F(r + 0x18);
                    const float o5 = HS_F(o + 0x14), r5 = HS_F(r + 0x14), o7 = HS_F(o + 0x1C), r7 = HS_F(r + 0x1C);
                    const float acc = o4 * r4, p6 = o6 * r6, p5 = o5 * r5;
                    const float d1 = acc + p5, acc2 = p6 + d1, p7 = o7 * r7;
                    const float dot = acc2 + p7;
                    const float sg = dot < 0.0f ? -f1 : f1;
                    HS_ADD(0x10, sg) HS_ADD(0x14, sg) HS_ADD(0x18, sg) HS_ADD(0x1C, sg)
                }
#undef HS_ADD
                HS_F(fr.arr[0] + (i << 2)) = HS_F(fr.arr[0] + (i << 2)) + f1;
            }
        }
        hs_mon(0x0076D2E0u, 0);
        v0 = 0;
        ra2 = s3;
        func_0054D3C0(s4, fr.arr[0], s3, ra3, t0);
    }
    hs_mon(0x0076D2F0u, 0);
    ra2 = HS_W(HS_MON);
    {   const uint32_t al = HS_W(HS_AL), base = fr.arr[3];
        HS_W(al + 0xC) = base;
        if (base == HS_W(al + 0x14)) {
            dc_mips_argsp = HS_A(&fr);
            v0 = ((hs_fn16)hs_ic_w(&hs_ic_fr0, HS_W(HS_W(al) + 0x20), HS_HI(ra2)))(al, base, ra2, ra3, HS_T, rf12, HS_FR);
        }
    }
    if (!(fr.arr[2] & 0x80000000u)) {
        const uint32_t al = HS_W(HS_AL);
        dc_mips_argsp = HS_A(&fr);
        v0 = func_00552AF0(al, fr.arr[0], (fr.arr[2] & 0x3FFFFFFFu) << 2, 0x16, HS_T, rf12, HS_FR);
    }
    return v0;
}
