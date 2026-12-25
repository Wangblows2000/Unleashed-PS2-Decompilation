/* func_0059F660 (hit, triangle, ray, result) -- (bin2asm, no decomp source): ray (two points) against a triangle (corners +0x20, +0x30, +0x40).
 * A hit nearer than result +0x10 stores its fraction there, the unit normal turned against the ray at +0 and -1 in the key at the current
 * depth (+0x40); hit = 1 or 0. The two debug timer entries (0x872F68, never with room) are left out.
 * Verification: tests/asm_c/test_phys2.sh (translation of the original against this, host). */
#include "ee_root.h"
#include <stdint.h>
typedef uint32_t u32; typedef float f32;
extern "C" void func_0059F660(u32 hit_, u32 t_, u32 r_, u32 o_) {   /* argmask: 4 0 0 - k */
    uint8_t *hit = (uint8_t *)(uintptr_t)hit_;
    const f32 *t = (const f32 *)(uintptr_t)(t_ + 0x20), *r = (const f32 *)(uintptr_t)r_; f32 *o = (f32 *)(uintptr_t)o_;
    const f32 x0 = t[0], y0 = t[1], z0 = t[2], x1 = t[4], y1 = t[5], z1 = t[6], x2 = t[8], y2 = t[9], z2 = t[10];
    const f32 ex = x1 - x0, ey = y1 - y0, ez = z1 - z0, gx = x2 - x0, gy = y2 - y0, gz = z2 - z0;
    const f32 nx = ey * gz - ez * gy, ny = ez * gx - ex * gz, nz = ex * gy - ey * gx;
    const f32 h = x0 * nx + y0 * ny + z0 * nz;
    const f32 a = nx * r[0] + ny * r[1] + nz * r[2] - h, b = nx * r[4] + ny * r[5] + nz * r[6] - h;
    if (!(a * b < 0.0f) && (a != 0.0f || b == 0.0f)) goto miss;
    {
        const f32 k = a / (a - b);
        if (!(k < o[4])) goto miss;
        const f32 lim = (nx * nx + ny * ny + nz * nz) * -1e-4f, j = 1.0f - k;
        const f32 px = j * r[0] + k * r[4], py = j * r[1] + k * r[5], pz = j * r[2] + k * r[6];
        const f32 ax = x0 - px, ay = y0 - py, az = z0 - pz, bx = x1 - px, by = y1 - py, bz = z1 - pz;
        if ((ay * bz - az * by) * nx + (az * bx - ax * bz) * ny + (ax * by - ay * bx) * nz < lim) goto miss;
        const f32 cx = x2 - px, cy = y2 - py, cz = z2 - pz;
        if ((by * cz - bz * cy) * nx + (bz * cx - bx * cz) * ny + (bx * cy - by * cx) * nz < lim) goto miss;
        if ((cy * az - cz * ay) * nx + (cz * ax - cx * az) * ny + (cx * ay - cy * ax) * nz < lim) goto miss;
        o[4] = k;
        const f32 l = ny * ny + nx * nx + nz * nz;
        f32 q = l == 0.0f ? 0.0f : 1.0f / ee_root(l), w = 0.0f;
        f32 ox = nx, oy = ny, oz = nz;
        if (a <= 0.0f) { ox = -ox; oy = -oy; oz = -oz; w = -w; }
        o[0] = ox * q; o[1] = oy * q; o[2] = oz * q; o[3] = w * q;
        ((u32 *)o)[8 + ((u32 *)o)[16]] = 0xFFFFFFFFu;
        *hit = 1;
        return;
    }
miss:
    *hit = 0;
}
