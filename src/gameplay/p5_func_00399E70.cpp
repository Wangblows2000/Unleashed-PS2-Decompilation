#include "common.h"
static inline f32 h2f(u16 h) {
    u32 v = h;
    u32 t = v << 13;
    u32 e = t & 0x0F800000;
    if (e == 0) {
        return 0.0f;
    }
    u32 m = t & 0x007FE000;
    u32 s = (v & 0x8000) ? 0x80000000 : 0;
    union { u32 i; f32 f; } u;
    u.i = m | (s | (e + 0x30000000));
    return u.f;
}
extern "C" void func_00399E70(f32* out, const u16* in, int axis) {
    f32 a = h2f(in[0]);
    f32 w = h2f(in[1]);
    out[3] = w;
    switch (axis) {
    case 0:
        out[0] = a;
        out[1] = 0.0f;
        out[2] = 0.0f;
        break;
    case 1:
        out[0] = 0.0f;
        out[1] = a;
        out[2] = 0.0f;
        break;
    case 2:
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = a;
        break;
    }
}
