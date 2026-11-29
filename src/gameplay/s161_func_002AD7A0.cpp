#include "common.h"
struct S2AD7A0 { char pad[0x134]; f32 a; f32 b; char pad2[0x1A2 - 0x13C]; u8 f1; u8 f0; };
extern "C" void func_002AD7A0(S2AD7A0* s) {
    if (s->f0 && s->f1) {
        if (s->a > 0.5f * s->b) s->a = s->b;
        else s->a = 0.0f;
    }
}
