/* func_00545270 (pose, bone) -- (bin2asm, no decomp source): the bone's transform in the model's space (+0x10, rows of 12 floats: position, rotation,
 * scale) from the local ones (+4), after its stale parents (flag 2; 8 marks the way down). Returns the bone's row.
 * Verification: tests/asm_c/test_anim.sh (translation of the original against this, host). */
#include <stdint.h>
typedef uint32_t u32; typedef float f32;
#define W(a) (*(const u32 *)(uintptr_t)(a))
extern "C" u32 func_00545270(u32 p, u32 n_) {   /* argmask: 2 0 0 - */
    const int n = (int)n_; int i = n;
    const int16_t *up = (const int16_t *)(uintptr_t)W(W(p) + 4); uint8_t *fl = (uint8_t *)(uintptr_t)W(p + 0x1C);
    const f32 *loc = (const f32 *)(uintptr_t)W(p + 4); f32 *mod = (f32 *)(uintptr_t)W(p + 0x10);
    while (fl[i] & 2) {
        const int q = up[i];
        if (q == -1) {
            const u32 *s = (const u32 *)(loc + 12 * i); u32 *d = (u32 *)(mod + 12 * i);
            for (int k = 0; k < 3; k++, s += 4, d += 4) { const u32 a = s[0], b = s[1], c = s[2], e = s[3]; d[0] = a; d[1] = b; d[2] = c; d[3] = e; }
            fl[i] &= ~2;
            break;
        }
        fl[i] |= 8; i = q;
    }
    for (i++; i <= n; i++) {
        if (!(fl[i] & 8)) continue;
        const f32 *a = mod + 12 * up[i], *b = loc + 12 * i; f32 *d = mod + 12 * i;
        const f32 x = a[4], y = a[5], z = a[6], w = a[7];
        {
            const f32 tx = b[0], ty = b[1], tz = b[2], h = w * w - 0.5f, k = x * tx + y * ty + z * tz;
            const f32 ox = tx * h + k * x + (y * tz - z * ty) * w, oy = ty * h + k * y + (z * tx - x * tz) * w, oz = tz * h + k * z + (x * ty - y * tx) * w;
            const f32 ow = b[3] * h + k * w + 0.0f * w;
            d[0] = a[0] + (ox + ox); d[1] = a[1] + (oy + oy); d[2] = a[2] + (oz + oz); d[3] = a[3] + (ow + ow);
        }
        {
            const f32 bx = b[4], by = b[5], bz = b[6], bw = b[7];
            const f32 ox = y * bz - z * by + w * bx + bw * x, oy = z * bx - x * bz + w * by + bw * y, oz = x * by - y * bx + w * bz + bw * z;
            d[7] = w * bw - (x * bx + y * by + z * bz);
            d[4] = ox; d[5] = oy; d[6] = oz;
        }
        for (int k = 8; k < 12; k++) d[k] = a[k] * b[k];
        fl[i] &= ~10;
    }
    return (u32)(uintptr_t)(mod + 12 * n);
}
