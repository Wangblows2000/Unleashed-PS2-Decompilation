/* NeParticle_Model::vfunc05 (model, colour, texture shift, matrix): one packet with a four-corner strip for the 2D program. Model +0x14: form
 * (1 corners with colour, 2 one colour, 3 corners with colour and texture, 4 one colour and texture), +0x18 corners, +0x1C texture corners
 * (4 u, then 4 v). Up to 24 an update (Apotos night, tutorial). func_00537240 / 0x537F00 (packet head) and 0x537260 / 0x537FD0 (its end) are
 * inside; the one colour is converted once, not once a corner. As the original, w of position and colour is left as it was in the buffer.
 * Test: tests/ee_ref/run.sh calls 000FF6E0. */
#include <stdint.h>
typedef uint8_t u8; typedef uint32_t u32; typedef float f32;
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define F(a) (*(volatile f32 *)(uintptr_t)(a))
#define G 0x00873F48u   /* the current packet context */
extern "C" {
void func_00525F00(u32 m), func_005371F0(void), func_005371B0(u32 end);
u32 func_005371A0(u32 kind);
}
static inline u32 colour(f32 c) {   /* 0..255 of c * 128, the compiler's float to unsigned */
    const f32 f = 128.0f * c;
    return f >= 2147483648.0f ? (u32)(int32_t)(f - 2147483648.0f) | 0x80000000u : (u32)(int32_t)f;
}
extern "C" void func_000FF6E0(u32 s, u32 col, u32 st, u32 m) {   /* argmask: 4 0 0 - */
    func_00525F00(m);
    func_005371F0();
    u32 p = func_005371A0(1);
    const u32 form = W(s + 0x14);
    if (form - 1 < 4) {
        const u32 tex = form >= 3, one = !(form & 1), g = W(G), c = g + ((u32)*(volatile uint16_t *)(uintptr_t)(g + 4) << 6);
        const u32 dbl = W(c + 0x44) ? 0x200 : 0;
        __builtin_prefetch((const void *)(uintptr_t)(p + 64));
        u32 v = W(s + 0x18);
        W(p) = 0x01000404; W(p + 4) = 0; W(p + 8) = 0; W(p + 0xC) = 0x6C000000u | dbl | (tex ? 14 : 10) << 16;   /* UNPACK: head + 4 corners */
        W(p + 0x10) = 4; W(p + 0x14) = 0; W(p + 0x18) = 0; W(p + 0x1C) = 0x340;
        W(p + 0x20) = 0x8004; W(p + 0x24) = 0x30024000; W(p + 0x28) = 0x412; W(p + 0x2C) = 0;   /* GIF tag: 4 x ST, RGBAQ, XYZ2 */
        W(c + 0x44) = W(c + 0x44) ^ 1;
        W(c + 0x48) = 0x11000000;
        p += 0x30;
        u32 k[4];
        if (one) for (int i = 0; i < 4; i++) k[i] = colour(F(col + 4 * i));
        for (int i = 0; i < 4; i++) {
            __builtin_prefetch((const void *)(uintptr_t)(p + 64));
            const u32 x = W(v), y = W(v + 4), z = W(v + 8);
            W(p) = x; W(p + 4) = y; W(p + 8) = z;
            if (one) { W(p + 0x10) = k[0]; W(p + 0x14) = k[1]; W(p + 0x18) = k[2]; W(p + 0x1C) = k[3]; v += form == 2 ? 16 : 24; }
            else { const u32 a = W(v + 12), b = W(v + 16), d = W(v + 20); W(p + 0x10) = a; W(p + 0x14) = b; W(p + 0x18) = d; v += form == 1 ? 24 : 32; }
            p += 0x20;
            if (tex) {
                const u32 t = W(s + 0x1C) + 4 * i;
                F(p) = F(st) + F(t); F(p + 4) = F(t + 16) + F(st + 4);
                p += 0x10;
            }
        }
        W(p) = 0x17000000; W(p + 4) = 0; W(p + 8) = 0; W(p + 0xC) = 0;   /* MSCNT */
        p += 0x10;
    }
    func_005371B0(p);
}
