/* Native, exact replacements of the game's matrix object wrappers over the NN library (ld --wrap, Makefile GAME_WRAPS; same contract as
 * src/platform/dc_drawsub.c). The originals build a matrix in their frame and copy it to its place, some twice; here it is built in place:
 * the callees read their sources before they write, as Matrix4_Multiply does (dc_mat4.c). Host test tests/asm_c/test_matobj.sh.
 *   func_001FA490 (d, s): copy. func_001FA500 (d, a, b): d = a b.
 *   func_001FA2C0 (d, angle): func_00520D60. func_001F9F50 (m, angle): m = m R.
 *   func_001FA1B0 (d, q): the unit matrix 0x7C2DE0 for a quaternion of length 0, else func_00520C60; func_001F8A30 (d, q): always that.
 *   func_001F9E80 (m, q): m = m R. The camera's matrix stack 0x872D78 (top at +0xC): func_000FEE10 (d): d = top; 0xFEE50 (m): top = m top;
 *   func_001EF2E0 (d, o): d = translation o+0x50 * rotation o+0x60 * scale o+0x70, the transform of a game object: three matrices and two
 *   products there; here the rotation's nine numbers times their scale. Of the original's sums only the sign of a zero is left to work out
 *   (mo_zero): every other term is a product with 0 (numbers must be finite, or the original gives NaN where this does not).
 *   func_002DADB0 (list): the 512 area flags 0x885BB0 from the areas (240 bytes each) the eye is in; nothing changes when it is in none.
 *   0xFEE90 (m): top = top m; 0xFF060: push; 0xFF040: push the unit matrix 0x759E40; func_0051CD10 (stack, s): top = s. */
#include <stdint.h>
#define MO_W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define MO_F(a) (*(volatile float *)(uintptr_t)(a))
#define MO_TOP MO_W(MO_W(0x00872D78u) + 0xC)

uint32_t func_005182E0(uint32_t, uint32_t), func_005184C0(uint32_t, uint32_t, uint32_t), func_0051CD20(uint32_t, uint32_t);
uint32_t func_00520C60(uint32_t, uint32_t), func_00520D60(uint32_t, uint32_t);
#ifdef __sh__
#define MO_BUF uint32_t buf[16] __attribute__((aligned(16)))
#else
#define MO_BUF static uint32_t buf[16] __attribute__((aligned(16)))   /* host test: an address below 4 GB */
#endif
#define MO_A ((uint32_t)(uintptr_t)buf)

uint32_t __wrap_func_001FA490(uint32_t d, uint32_t s) { return func_005182E0(d, s); }
uint32_t __wrap_func_001FA500(uint32_t d, uint32_t a, uint32_t b) { return func_005184C0(d, a, b); }
uint32_t __wrap_func_001FA2C0(uint32_t d, uint32_t ang) { return func_00520D60(d, ang); }
uint32_t __wrap_func_001F9F50(uint32_t m, uint32_t ang) {
    MO_BUF;
    func_00520D60(MO_A, ang);
    return func_005184C0(m, m, MO_A);
}
static inline __attribute__((always_inline)) uint32_t mo_quat(uint32_t d, uint32_t q) {
    const float y = MO_F(q + 4), x = MO_F(q), z = MO_F(q + 8), w = MO_F(q + 12);
    if (((y * y + x * x) + z * z) + w * w == 0.0f) return func_005182E0(d, 0x007C2DE0u);
    return func_00520C60(d, q);
}
uint32_t __wrap_func_001FA1B0(uint32_t d, uint32_t q) { return mo_quat(d, q); }
uint32_t __wrap_func_001F8A30(uint32_t d, uint32_t q) { return func_00520C60(d, q); }
uint32_t __wrap_func_001F9E80(uint32_t m, uint32_t q) {
    MO_BUF;
    mo_quat(MO_A, q);
    return func_005184C0(m, m, MO_A);
}
/* element k of a row, term by term: r its rotation row, tk the translation, s the scale's row */
static __attribute__((noinline)) float mo_zero(const float *R, float tk, float s, uint32_t jk) {
    const uint32_t j = jk >> 2, k = jk & 3;
    float d = 0.0f;
    for (uint32_t i = 0; i < 3; i++) {
        const float *r = R + 4 * i;
        const float f = ((r[0] * (k == 0 ? 1.0f : 0.0f) + r[1] * (k == 1 ? 1.0f : 0.0f)) + r[2] * (k == 2 ? 1.0f : 0.0f)) + tk * r[3];
        const float p = f * (i == j ? s : 0.0f);
        d = i ? d + p : p;
    }
    return d + (0.0f + tk) * 0.0f;
}
extern float dc_vu0_vf[32][4];
uint32_t __wrap_func_001EF2E0(uint32_t d, uint32_t o) {
    typedef float __attribute__((may_alias)) mo_f;
    MO_BUF;
    const float t[3] = { MO_F(o + 0x50), MO_F(o + 0x54), MO_F(o + 0x58) }, s[3] = { MO_F(o + 0x70), MO_F(o + 0x74), MO_F(o + 0x78) };
    mo_quat(MO_A, o + 0x60);
    __asm__ __volatile__("" : : : "memory");
    const mo_f *r = (const mo_f *)buf;
    mo_f *q = (mo_f *)(uintptr_t)(d & ~15u);
    for (uint32_t j = 0; j < 3; j++, r += 4, q += 4) {
        for (uint32_t k = 0; k < 3; k++) {
            const float v = r[k] * s[j];
            q[k] = __builtin_expect(v != 0.0f, 1) ? v : mo_zero((const float *)buf, t[k], s[j], j << 2 | k);
        }
        q[3] = 0.0f;
    }
    for (uint32_t k = 0; k < 3; k++) q[k] = 0.0f + t[k];
    q[3] = 1.0f;
    for (uint32_t k = 0; k < 4; k++) dc_vu0_vf[10][k] = q[(int)k - 12];
    return 0;
}
/* eye = view (0x872F48) + 0xD0. An area: sphere +0x10 (squared radius +8), then its box: matrix +0x30, half sides +0x20; own flag (+0 * 64 +
 * +4) and those of the +0xC pairs at +0x70. The original clears the table first and puts it back when no area was hit. */
uint32_t __wrap_func_002DADB0(uint32_t list) {
    const uint32_t eye = MO_W(0x00872F48u) + 0xD0;
    const float x = MO_F(eye), y = MO_F(eye + 4), z = MO_F(eye + 8);
    volatile uint8_t *const flags = (volatile uint8_t *)(uintptr_t)0x00885BB0u;
    uint32_t a = MO_W(list + 0x1C), hit = 0;
    const uint32_t end = a + 240 * MO_W(list + 0x18);
    for (; a != end; a += 240) {
        const float dy = y - MO_F(a + 0x14), dx = x - MO_F(a + 0x10), dz = z - MO_F(a + 0x18);
        if (!((dy * dy + dx * dx) + dz * dz <= MO_F(a + 8))) continue;
        uint32_t k = 0;
        for (; k < 12; k += 4) {
            const uint32_t m = a + 0x30 + k;
            const float p = MO_F(m + 0x30) + ((MO_F(m + 0x10) * y + MO_F(m) * x) + MO_F(m + 0x20) * z), h = MO_F(a + 0x20 + k);
            if (p < -h || h < p) break;
        }
        if (k < 12) continue;
        if (!hit) { hit = 1; for (uint32_t i = 0; i < 512; i += 4) MO_W(0x00885BB0u + i) = 0; }
        const int32_t n = (int32_t)MO_W(a + 0xC);
        for (int32_t i = 0; i < n; i++) flags[(MO_W(a + 0x70 + 8 * i) << 6) + MO_W(a + 0x74 + 8 * i)] = 1;
        flags[(MO_W(a) << 6) + MO_W(a + 4)] = 1;
    }
    return 0;
}
uint32_t __wrap_func_000FEE10(uint32_t d) { return func_005182E0(d, MO_TOP); }
uint32_t __wrap_func_000FEE50(uint32_t m) { const uint32_t t = MO_TOP; return func_005184C0(t, m, t); }
uint32_t __wrap_func_000FEE90(uint32_t m) { const uint32_t t = MO_TOP; return func_005184C0(t, t, m); }
uint32_t __wrap_func_000FF060(void) { return func_0051CD20(MO_W(0x00872D78u), 0); }
uint32_t __wrap_func_000FF040(void) { return func_0051CD20(MO_W(0x00872D78u), 0x00759E40u); }
uint32_t __wrap_func_0051CD10(uint32_t st, uint32_t s) { return func_005182E0(MO_W(st + 0xC), s); }
