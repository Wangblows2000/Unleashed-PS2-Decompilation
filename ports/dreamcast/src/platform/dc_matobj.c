/* Native, exact replacements of the game's matrix object wrappers over the NN library (ld --wrap, Makefile GAME_WRAPS; same contract as
 * src/platform/dc_drawsub.c). The originals build a matrix in their frame and copy it to its place, some twice; here it is built in place:
 * the callees read their sources before they write, as Matrix4_Multiply does (dc_mat4.c). Host test tests/asm_c/test_matobj.sh.
 *   func_001FA490 (d, s): copy. func_001FA500 (d, a, b): d = a b.
 *   func_001FA2C0 (d, angle): func_00520D60. func_001F9F50 (m, angle): m = m R.
 *   func_001FA1B0 (d, q): the unit matrix 0x7C2DE0 for a quaternion of length 0, else func_00520C60; func_001F8A30 (d, q): always that.
 *   func_001F9E80 (m, q): m = m R. The camera's matrix stack 0x872D78 (top at +0xC): func_000FEE10 (d): d = top; 0xFEE50 (m): top = m top;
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
uint32_t __wrap_func_000FEE10(uint32_t d) { return func_005182E0(d, MO_TOP); }
uint32_t __wrap_func_000FEE50(uint32_t m) { const uint32_t t = MO_TOP; return func_005184C0(t, m, t); }
uint32_t __wrap_func_000FEE90(uint32_t m) { const uint32_t t = MO_TOP; return func_005184C0(t, t, m); }
uint32_t __wrap_func_000FF060(void) { return func_0051CD20(MO_W(0x00872D78u), 0); }
uint32_t __wrap_func_000FF040(void) { return func_0051CD20(MO_W(0x00872D78u), 0x00759E40u); }
uint32_t __wrap_func_0051CD10(uint32_t st, uint32_t s) { return func_005182E0(MO_W(st + 0xC), s); }
