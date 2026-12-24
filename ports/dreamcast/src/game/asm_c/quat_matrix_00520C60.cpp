/* func_00520C60 -- decomp src/gameplay/s53_func_00520C60.cpp: matrix (a0, 16-byte aligned) from the quaternion x, y, z, w (a1).
 * The original goes through VU0 (28 vector operations); here the nine products it needs, in its order (product, then one
 * subtraction, doubled), with the sign of the zero in the fourth column. Nobody reads the VU0 registers it leaves (all callers looked at).
 * Verification: tests/asm_c/test_hot.sh (translation of the original against this, host). */
#include <stdint.h>
extern "C" void func_00520C60(uint32_t m, uint32_t q) {   /* argmask: 2 0 0 - k */
    const float *s = (const float *)(uintptr_t)q;
    float *d = (float *)(uintptr_t)m;
    const float x = s[0], y = s[1], z = s[2], w = 0.0f + s[3];
    const float zx = 0.0f * x, zy = 0.0f * y, zz = 0.0f * z;
#define D2(a, b) ({ const float r_ = (a) - (b); r_ + r_; })
    /* rows 1 and 2 of the original hold 0 + z, 0 + x, 0 + y, 0 - x, 0 - y, 0 - z */
    const float px = 0.0f + x, py = 0.0f + y, pz = 0.0f + z, nx = 0.0f - x, ny = 0.0f - y, nz = 0.0f - z;
    d[0]  = D2(nz * z, py * y) + 1.0f; d[1]  = D2(w * z, nx * y);         d[2]  = D2(px * z, w * y);         d[3]  = D2(zz, zy);
    d[4]  = D2(py * x, w * z);         d[5]  = D2(nx * x, pz * z) + 1.0f; d[6]  = D2(w * x, ny * z);         d[7]  = D2(zx, zz);
    d[8]  = D2(w * y, nz * x);         d[9]  = D2(pz * y, w * x);         d[10] = D2(ny * y, px * x) + 1.0f; d[11] = D2(zy, zx);
    d[12] = 0.0f; d[13] = 0.0f; d[14] = 0.0f; d[15] = 1.0f;
}
