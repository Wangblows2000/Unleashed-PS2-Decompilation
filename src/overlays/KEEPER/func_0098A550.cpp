#include "common.h"
struct T { u8 p0[0x1110]; s32 unk1110; u8 p1[4]; s32 unk1118; f32 unk111C; f32 unk1120; s32 unk1124; };
extern "C" void func_0067ECC8(void* d, s32 c, u32 n);
extern "C" void func_0098A550(T* s, s32 n, f32 v) {
    if (s->unk1110 == 0) {
        func_0067ECC8(&s->unk1110, 0, 0x60);
        s->unk111C = v;
        s->unk1120 = v;
        if (n < 0) {
            s->unk1124 = 1;
            s->unk1118 = 0;
        } else {
            s->unk1124 = 0;
            s->unk1118 = n;
        }
        s->unk1110 = 1;
    }
}
