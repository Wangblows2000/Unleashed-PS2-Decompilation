/* func_0029DA80 (camera c): from the view matrix at + 0x100 the camera's place in the world and the four side planes of its
 * view (point + unit normal each). Six times an update on every stage. Callees inlined: 0x29E110 copy, 0xD7AF0 / 0xD7B90
 * inverse, 0xD8000 turn about y by half a circle (sine and cosine of 0x8000 from the game's table: -0, -1), 0x517F30.
 * A singular matrix: the original then goes on with whatever its stack held; here the matrix stays as it is.
 * Test: tests/asm_c/test_frustum.sh. */
#include "vec3.h"
typedef int32_t s32;
#define F(a) (*(f32 *)(uintptr_t)(a))
#define K_ANG F(0x0087009Cu)   /* 2 pi / 65536 */
extern "C" f32 func_0067B358(f32 x);   /* tangent */

V_INL void put(u32 a, const V3 &v) { F(a) = v.x; F(a + 4) = v.y; F(a + 8) = v.z; }
/* the original's madd chains start at + 0 */
V_INL f32 det2(f32 a, f32 b, f32 c, f32 d) { return (0.0f + a * b) - c * d; }

extern "C" void func_0029DA80(u32 c) {
    const f32 *m = (const f32 *)(uintptr_t)(c + 0x100);
    const f32 a = m[0], b = m[1], d = m[2], e = m[4], f = m[5], g = m[6], h = m[8], i = m[9], j = m[10];
    const f32 x = m[12], y = m[13], z = m[14];
    V3 r = { a, b, d }, u = { e, f, g }, w = { h, i, j }, p = { x, y, z };
    const f32 det = j * (a * f) + d * (e * i) + g * (h * b) - g * (a * i) - j * (e * b) - d * (h * f);
    if (det != 0.0f) {
        const f32 k = 1.0f / det;
        r = { k * det2(f, j, g, i), k * det2(d, i, b, j), k * det2(b, g, d, f) };
        u = { k * det2(g, h, e, j), k * det2(a, j, d, h), k * det2(d, e, a, g) };
        w = { k * det2(e, i, f, h), k * det2(b, h, a, i), k * det2(a, f, b, e) };
        p = { k * ((0.0f + z * (f * h)) + y * (e * j) + x * (g * i) - z * (e * i) - x * (f * j) - y * (g * h)),
              k * ((0.0f + x * (b * j)) + z * (a * i) + y * (d * h) - y * (a * j) - z * (b * h) - x * (d * i)),
              k * ((0.0f + z * (b * e)) + y * (a * g) + x * (d * f) - z * (a * f) - x * (b * g) - y * (d * e)) };
    }
    const f32 co = -1.0f, si = -0.0f;
    const V3 r0 = r, w0 = w;
    r = { co * r0.x - si * w0.x, co * r0.y - si * w0.y, co * r0.z - si * w0.z };
    w = { co * w0.x + si * r0.x, co * w0.y + si * r0.y, co * w0.z + si * r0.z };

    put(c + 0x0C, w);
    put(c, v_add(v_mul(w, F(c + 0xA4)), p));
    put(c + 0x84, v_mul(w, -1.0f));
    put(c + 0x78, v_add(v_mul(w, F(c + 0xA8)), p));
    const f32 t = func_0067B358(K_ANG * (f32)(*(s32 *)(uintptr_t)(c + 0x9C) >> 1));
    const f32 tx = F(c + 0xA0) * t, sx = tx * tx, nx = 1.0f + sx, sy = t * t, ny = 1.0f + sy;
    const V3 wx = v_mul(w, sx / nx), rx = v_mul(r, tx / nx), wy = v_mul(w, sy / ny), uy = v_mul(u, t / ny);
    put(c + 0x18, p); put(c + 0x24, v_unit(v_sub(wx, rx)));
    put(c + 0x30, p); put(c + 0x3C, v_unit(v_add(wx, rx)));
    put(c + 0x48, p); put(c + 0x54, v_unit(v_add(wy, uy)));
    put(c + 0x60, p); put(c + 0x6C, v_unit(v_sub(wy, uy)));
}
