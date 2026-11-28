#include "common.h"
struct S { u8 p0[0x50]; s32 w50; u8 p1[0x60 - 0x54]; f32 f60; u8 p2[0x6C - 0x64]; f32 f6C; f32 f70; s32 w74; u8 p3[0x90 - 0x78]; s32* p90; };
extern "C" f32 func_001EC4E0(f32);
extern "C" void func_0099CA20(S*, s32);
extern "C" void func_0099C960(S*);
extern "C" void func_0099CBA0(S*);
extern "C" void func_0099C7E0(S* s, f32 dt) {
    if (*s->p90 == 0) { s->w50 = 0; return; }
    if (s->w50 != 0) {
        s->f70 = s->f70 + func_001EC4E0(dt);
        if (!(s->f70 < 1.0f)) {
            if (s->w74 == 0) { func_0099CA20(s, 1); s->w74 = 1; }
        }
        if (s->f6C >= s->f60) { func_0099C960(s); s->f6C = 0; }
        else s->f6C = s->f6C + func_001EC4E0(dt);
    }
    func_0099CBA0(s);
}
