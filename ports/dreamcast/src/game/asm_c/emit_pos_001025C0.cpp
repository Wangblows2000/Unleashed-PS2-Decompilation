/* func_001025C0 (emission, parameters p, point / direction a2, a3): one particle's place on a disc or ball round the emission's axis, on the top
 * of the effects' matrix stack: turned to look along the axis, moved to the place, turned along the particle's own direction with the random spread
 * and scaled. About 12 calls an update in Savannah Citadel's night; the original goes through 40 small functions, for each roll angle it pushes a
 * matrix, transposes it and takes one vector through it. Here the matrix is changed in place and the vector goes against the rows; the first,
 * separate matrix is a local one. The random numbers are taken in the original's order. Test: tests/asm_c/test_emitpos.sh.
 * The stack has room for the three pushes of the original (the effects never fill it), so its "full" case is not kept. */
#include "vec3.h"
#include "ic.h"
typedef int32_t s32;
#define W(a) (*(u32 *)(uintptr_t)(a))
#define F(a) (*(f32 *)(uintptr_t)(a))
#define I(a) ((f32)(s32)W(a))
#define NOI __attribute__((noinline))
extern "C" {
u32 func_00518650(u32 d, u32 m, s32 ang), func_005186D0(u32 d, u32 m, s32 ang), func_00518750(u32 d, u32 m, s32 ang);   /* turn about x, y, z */
f32 func_0067B4B8(f32 y, f32 x);
}
static NOI u32 rnd(void) {   /* 0x680488 & 0x7FFF */
    uint64_t *s = (uint64_t *)(uintptr_t)(W(0x0077F760u) + 0xA8);
    const uint64_t v = *s * 0x5851F42D4C957F2Dull + 1;
    *s = v;
    return (u32)(v >> 32) & 0x7FFFu;
}
static NOI f32 unit(void) { return 0x1p-15f * (f32)(s32)rnd(); }
static NOI s32 deg(u32 a) { return (s32)ee_div(65536.0f * I(a), 360.0f); }
typedef f32 (*trig_t)(u32);
static NOI f32 trig(u32 slot, u32 a) { static dc_ic_t ic[2]; return ((trig_t)mips_ic(&ic[slot == 0x00870A20u], W(slot)))(a); }
#define COS(a) trig(0x00870A1Cu, a)
#define SIN(a) trig(0x00870A20u, a)
static NOI s32 angle(f32 y, f32 x) { return (s32)(F(0x008700B4u) * func_0067B4B8(y, x)); }
static NOI u32 around(u32 a) { return ((a << 1) * (rnd() >> 4) - (a << 11)) >> 11; }   /* a random angle up to a, both ways */
static NOI s32 within(u32 a) { const u32 d = (u32)deg(a); return (s32)(((d * (rnd() >> 4)) >> 10) - d); }
static NOI f32 between(u32 a) { const f32 lo = F(a), d = F(a + 4) - lo; return (0.0f + lo) + d * unit(); }
/* m turned to look along v */
static NOI void look(f32 *m, const V3 &v) {
    const u32 t = (u32)(uintptr_t)m;
    const f32 len = ee_root(v.z * v.z + v.x * v.x);
    func_005186D0(t, t, angle(v.x, v.z));
    func_00518650(t, t, angle(-v.y, len));
}
/* and turned about that axis until u lies in its yz plane */
static NOI void roll(f32 *m, const V3 &u, int back) {
    const f32 x = m[0] * u.x + m[1] * u.y + m[2] * u.z, y = m[4] * u.x + m[5] * u.y + m[6] * u.z;
    const u32 t = (u32)(uintptr_t)m;
    func_00518750(t, t, back ? -angle(x, y) : angle(-x, y));
}
extern "C" u32 func_001025C0(u32, u32 p, u32 a2, u32 a3) {
#ifdef __sh__
    f32 m[16] __attribute__((aligned(16)));
#else
    static f32 m[16] __attribute__((aligned(16)));   /* host test: an address below 4 GB */
#endif
    const f32 eps = F(0x00870078u);
    f32 lo = F(p + 0x17C), hi = F(p + 0x180);
    if (lo <= eps) lo = eps;
    if (hi <= eps) hi = eps;
    const f32 part = unit();
    const u32 mode = W(p + 0x174), axis = mode == 1 ? a2 : a3, up = mode == 1 ? a3 : a2;
    for (int i = 0; i < 16; i++) m[i] = F(0x00759E40u + 4 * i);
    look(m, v_get(axis));
    if (up) roll(m, v_get(up), 0);
    const f32 r = (0.0f + lo) + part * (hi - lo);
    const u32 wide = (u32)deg(p + 0x178);
    V3 v;
    const u32 a = around(wide);
    if (!W(p + 0x170)) { v.x = r * SIN(a); v.y = 0.0f; v.z = r * COS(a); }
    else {
        const u32 b = around(wide);
        const f32 c = r * COS(b);
        v.x = c * SIN(a); v.y = r * SIN(b); v.z = c * COS(a);
    }
    const V3 at = { m[12] + ((m[4] * v.y + m[0] * v.x) + m[8] * v.z), m[13] + ((m[5] * v.y + m[1] * v.x) + m[9] * v.z), m[14] + ((m[6] * v.y + m[2] * v.x) + m[10] * v.z) };
    f32 *const t = (f32 *)(uintptr_t)W(W(0x00872D78u) + 0xC);
    const u32 ta = (u32)(uintptr_t)t;
    for (int k = 0; k < 3; k++) t[12 + k] = ((t[k] * at.x + t[4 + k] * at.y) + t[8 + k] * at.z) + t[12 + k];
    t[15] = 1.0f;
    const u32 way = W(p + 0x184);
    const V3 d = way == 2 ? v_unit(at) : v_get(way == 1 ? a3 : a2), e = v_get(way == 2 ? (mode == 1 ? a3 : a2) : way == 1 ? a2 : a3);
    look(t, d);
    const s32 s0 = deg(p + 0x188), s1 = deg(p + 0x18C);
    const u32 s = (u32)(s0 + (s32)(part * (f32)(s1 - s0)));
    const u32 A = around(s), B = around(s);
    const f32 cb = COS(B), x = cb * SIN(A);
    const V3 q = { x, SIN(B), cb * COS(A) };
    look(t, q);
    roll(t, e, 1);
    func_005186D0(ta, ta, within(p + 0x194));
    func_00518750(ta, ta, within(p + 0x190));
    const f32 sy = between(p + 0x1A0), sz = between(p + 0x198);
    for (int k = 0; k < 3; k++) { t[4 + k] = t[4 + k] * sy; t[8 + k] = t[8 + k] * sz; }
    return 0;
}
