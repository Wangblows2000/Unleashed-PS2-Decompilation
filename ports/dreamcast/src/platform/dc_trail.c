/* 0x3F96B0 (trail): the ribbon behind something that moves, two bands of n segments between its left edge, middle and right edge, built from the ring of 64 poses that
 * the trail keeps, each update anew. Same steps and same float operations as the original, whose vector class makes ~40 calls and as many copies a segment.
 * trail: +0 newest pose, +4 segments, +0x10 colour, +0x18 shown, +0x1C runs on (+0x1090 its way), +0x20 kind, +0x30 texture name, +0x40 64 poses {left, place, right, way},
 * +0x1040 middle, +0x1050 last place, +0x1060 step, +0x1070 left, +0x1080 right, +0x1094 / +0x1098 width, +0x109C blend.
 * Host test: tests/asm_c/test_trail.sh. */
#include <stdint.h>

typedef uint32_t __attribute__((may_alias)) tr_u32;
typedef float __attribute__((may_alias)) tr_f32;
#define W(a) (*(volatile tr_u32 *)(uintptr_t)(a))
#define F(a) (*(volatile tr_f32 *)(uintptr_t)(a))
#define A32(p) ((uint32_t)(uintptr_t)(p))

uint32_t func_00525EF0(uint32_t), func_00509170(uint32_t), func_00539F80(uint32_t, uint32_t, uint32_t), func_00509500(uint32_t, uint32_t, uint32_t);
uint32_t func_005096A0(uint32_t, uint32_t), func_005256E0(uint32_t, uint32_t), func_00528130(uint32_t), func_00527EB0(uint32_t), func_00525660(uint32_t);
uint32_t func_00526050(uint32_t, uint32_t, uint32_t, uint32_t), func_005265A0(uint32_t, uint32_t, uint32_t), func_005267A0(void);
#ifdef __sh__
#define TR_BUF
#else
#define TR_BUF static   /* 32-bit addresses in the host test */
#endif

typedef struct { float x, y, z; uint32_t c; float u, v; } tr_v;
static inline void tr_put(tr_v *o, float x, float y, float z, const float *w, uint32_t c, float u, float v) {
    if (w) { x = x + w[0]; y = y + w[1]; z = z + w[2]; }
    o->x = x; o->y = y; o->z = z; o->c = c; o->u = u; o->v = v;
}
static uint32_t tr_names(void) {   /* the table of texture names, made at its first use */
    if (!W(0x00873C08u)) {
        if (!*(volatile uint8_t *)(uintptr_t)0x00872C60u) {
            func_00509170(0x00877240u);
            func_00539F80(0x00877240u, 0x005091C0u, 0x008915E8u);
            *(volatile uint8_t *)(uintptr_t)0x00872C60u = 1;
        }
        W(0x00873C08u) = 0x00877240u;
    }
    return W(0x00873C08u);
}
static __attribute__((always_inline)) inline void *tr_to(uint32_t a) {   /* as ic.h: a word >= 0x40000000 is the function itself */
    extern void *mips_resolve(uint32_t);
    return __builtin_expect((int32_t)(a << 1 | a) < 0, 1) ? (void *)(uintptr_t)a : mips_resolve(a);
}
uint32_t __wrap_func_003F96B0(uint32_t t) {
    TR_BUF tr_v band[2][128] __attribute__((aligned(32)));
    if (!W(t + 0x18)) return 0;
    const int32_t n = (int32_t)W(t + 4);
    if (n < (int32_t)(W(0x00871FECu) << 3)) return 0;
    const uint32_t kind = W(t + 0x20), runs = W(t + 0x1C), c = W(t + 0x10), all = c | 0xFFFFFF00u;
    const float half = F(!kind || kind == 2 ? t + 0x1098 : t + 0x1094) / 2.0f;
    const float dway = F(0x00871FE4u), dwide = F(0x00871FE8u), k = F(0x00871FF0u), k1 = 1.0f - k, ks = F(0x00870074u), ks1 = 1.0f - ks, own = runs ? F(t + 0x1090) : 0.0f;
    float way = 0.0f, wide = half, m[3], last[3], d[3], l[3], r[3], w[3];
    uint32_t at = W(t) & 0x3F;
    tr_v *a = band[0], *b = band[1];
    for (int j = 0; j < 3; j++) { m[j] = F(t + 0x1040 + 4 * j); last[j] = F(t + 0x1050 + 4 * j); d[j] = F(t + 0x1060 + 4 * j); l[j] = F(t + 0x1070 + 4 * j); r[j] = F(t + 0x1080 + 4 * j); }
    for (int32_t i = 0; i < n; i++, a += 2, b += 2, at = (at - 1) & 0x3F) {
        const uint32_t e = t + 0x40 + 64 * at;
        way = way + dway;
        wide = wide + dwide;
        if (runs) way = way + own;
        __builtin_prefetch((const void *)(uintptr_t)(t + 0x40 + 64 * ((at - 1) & 0x3F)));
        for (int j = 0; j < 3; j++) w[j] = F(e + 0x30 + 4 * j) * way;
        if (i == 0) {
            for (int j = 0; j < 3; j++) {
                m[j] = last[j] = F(e + 0x10 + 4 * j);
                l[j] = F(e + 4 * j) * wide;
                r[j] = F(e + 0x20 + 4 * j) * wide;
            }
        } else {
            for (int j = 0; j < 3; j++) {
                const float p = F(e + 0x10 + 4 * j);
                if (i == 1) d[j] = p - last[j];
                else d[j] = (p - last[j]) * ks1 + d[j] * ks;
                last[j] = p;
                m[j] = m[j] + d[j];
                l[j] = l[j] * k1 + (F(e + 4 * j) * wide) * k;
                r[j] = r[j] * k1 + (F(e + 0x20 + 4 * j) * wide) * k;
            }
        }
        const float u = i == 0 ? 0.0f : i == n - 1 ? 1.0f : (float)i / (float)n;
        const uint32_t cc = i && i == n - 1 ? c : all;
        const float *const add = i || runs ? w : 0;
        tr_put(a, m[0] + l[0], m[1] + l[1], m[2] + l[2], add, cc, u, 0.0f);
        tr_put(a + 1, m[0], m[1], m[2], add, cc, u, 0.5f);
        tr_put(b, m[0], m[1], m[2], add, cc, u, 0.5f);
        tr_put(b + 1, m[0] + r[0], m[1] + r[1], m[2] + r[2], add, cc, u, 1.0f);
    }
    for (int j = 0; j < 3; j++) { F(t + 0x1040 + 4 * j) = m[j]; F(t + 0x1050 + 4 * j) = last[j]; F(t + 0x1060 + 4 * j) = d[j]; F(t + 0x1070 + 4 * j) = l[j]; F(t + 0x1080 + 4 * j) = r[j]; }
    const uint32_t o = W(0x00872CACu);
    func_00525EF0(((uint32_t (*)(uint32_t))tr_to(W(W(o) + 0x24)))(o));
    func_00509500(tr_names(), t + 0x30, 0);
    const uint32_t tex = func_005096A0(tr_names(), t + 0x30), blend = W(t + 0x109C);
    if (blend < 3) func_005256E0(tex, blend ? 0 : kind);
    func_00528130(2);
    func_00527EB0(0);
    func_00525660(0);
    func_00526050(4, 1, 0, 0);
    func_005265A0(1, A32(band[0]), n > 0 ? 2 * n : 0);
    func_005265A0(1, A32(band[1]), n > 0 ? 2 * n : 0);
    func_005267A0();
    return 0;
}
