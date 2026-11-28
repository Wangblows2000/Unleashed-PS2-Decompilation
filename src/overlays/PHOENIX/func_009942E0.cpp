#include "common.h"
struct M;
struct V2 { f32 x; f32 y; };
struct O { u8 unk0[0xA28]; M* unkA28; s32 unkA2C; u8 pad[0xC18 - 0xA30]; s32 unkC18; u8 pad2[0xCF0 - 0xC1C]; s32 unkCF0; u8 pad3[4]; s32 unkCF8; };
extern "C" void func_00279210(O*, s32);
extern "C" s32 func_00298870(M*, s32);
extern "C" void func_00298E00(M*, s32, V2);
extern "C" void func_00298C50(M*, s32, s32);
extern "C" s32 func_009942E0(O* s) {
    s->unkC18 = 1;
    s->unkCF0 = 0;
    if (s->unkCF8) {
        func_00279210(s, 0);
        s->unkCF8 = 0;
    }
    V2 v;
    v.y = 0.0f; v.x = 0.0f;
    s->unkA2C = func_00298870(s->unkA28, 5);
    func_00298E00(s->unkA28, s->unkA2C, v);
    func_00298C50(s->unkA28, s->unkA2C, 1);
    return 1;
}
