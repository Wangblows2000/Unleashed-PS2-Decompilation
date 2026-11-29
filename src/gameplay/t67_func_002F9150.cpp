#include "common.h"
extern "C" s32 func_00680488();
struct S { char pad[0x70]; s32 mode; char pad2[0x9A0 - 0x74]; f32 out; char pad3[0x9E4 - 0x9A4]; f32 a1, b1, a2, b2, a3, b3; };
static inline f32 frand() { return (f32)func_00680488() * 4.656613e-10f; }
extern "C" void func_002F9150(S* s) {
    f32 lo, hi;
    switch (s->mode) {
    case 0:
        lo = 5.0f;
        hi = 20.0f;
        break;
    case 1:
        lo = s->a1;
        hi = s->b1;
        break;
    case 2:
        lo = s->a2;
        hi = s->b2;
        break;
    case 3:
    default:
        lo = s->a3;
        hi = s->b3;
        break;
    }
    s->out = 60.0f * (lo + (hi - lo) * frand());
}
