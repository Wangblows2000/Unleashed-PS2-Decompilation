#include "common.h"
struct V2 { f32 x; f32 y; };
struct U { u8 unk0[0x74]; f32 unk74; };
struct O { u8 unk0[0x994]; U* unk994; u8 pad[0x1110 - 0x998]; s32 unk1110; };
extern "C" s32 func_00447530(U*, s32, f32, f32);
extern "C" void func_00447C80(U*);
extern "C" s32 func_00989BF0(O* s, V2 v) {
    if (!(s->unk994->unk74 < v.x)) return 1;
    s->unk1110 = 0;
    s32 r = func_00447530(s->unk994, 1, v.y, v.x);
    func_00447C80(s->unk994);
    return r;
}
