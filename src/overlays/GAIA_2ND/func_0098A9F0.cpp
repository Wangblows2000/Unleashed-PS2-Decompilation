#include "common.h"
struct T { u8 p0[0x2C]; f32 unk2C; f32 unk30; f32 unk34; s32 unk38; f32 unk3C; u8 p1[0x58 - 0x40]; s32 unk58; u8 p2[0x69 - 0x5C]; u8 unk69; };
extern "C" void func_0098A9F0(T* s, u8 flag, f32 v) {
    s->unk69 = flag;
    if (flag) {
        s->unk58 = 1;
        s->unk30 = s->unk2C;
        s->unk34 = 0.0f;
        s->unk38 = 0;
        if (v > 0.0f) {
            s->unk3C = v;
        } else {
            s->unk3C = 0.0f;
            s->unk2C = s->unk34;
        }
    }
}
