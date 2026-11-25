#include "common.h"
struct T { u8 p0[0x2C]; f32 unk2C; f32 unk30; f32 unk34; s32 unk38; f32 unk3C; };
extern "C" void func_0098A9B0(T* s, f32 a, f32 b) {
    s->unk30 = s->unk2C;
    s->unk34 = a;
    s->unk38 = 0;
    if (b > 0.0f) {
        s->unk3C = b;
    } else {
        s->unk3C = 0.0f;
        s->unk2C = s->unk34;
    }
}
