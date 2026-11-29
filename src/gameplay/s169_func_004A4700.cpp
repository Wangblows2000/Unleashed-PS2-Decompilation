#include "common.h"
struct S { char pad[0x64]; s32 f64; s32 f68; char pad2[0xB4 - 0x6C]; f32 fB4; };
extern "C" void func_00343390(s32, s32);
extern "C" void func_004A4700(S* s) {
    if (s->f68 != -1) {
        func_00343390(s->f64, s->f68);
        s->f68 = -1;
        s->fB4 = 1.0f;
    }
}
