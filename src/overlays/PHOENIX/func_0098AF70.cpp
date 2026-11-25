#include "common.h"
struct T { u8 p0[0xBB4]; s32 unkBB4; s32 unkBB8; u8 p1[4]; s32 unkBC0; s32 unkBC4; u8 p2[4]; s32 unkBCC; };
extern "C" void func_0098E5D0(T* s, f32 t, s32 a, s32 b, s32 c);
extern "C" void func_0098AF70(T* s) {
    s->unkBB4 = 0;
    s->unkBB8 = 0;
    s->unkBC0 = 0;
    s->unkBC4 = 0;
    s->unkBCC = 1;
    func_0098E5D0(s, 0.2f, 0xE, 0, 0);
    s->unkBB4 = 0;
}
