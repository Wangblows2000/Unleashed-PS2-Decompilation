#include "common.h"
struct Q { u8 b[0x10]; };
struct S { u8 p0[0x530]; u8 u530[0x10]; u8 p1[0xDB0 - 0x540]; s32 uDB0; f32 fDB4; };
extern "C" void func_00517760(Q*);
extern "C" f32 func_0098D2F0(S*);
extern "C" void func_00517780(Q*, s32, f32, f32, f32);
extern "C" void func_00516E70(void*, Q*, void*);
extern "C" void func_00516EF0(void*, void*);
extern "C" void func_0098BB10(S* s) {
    Q q;
    func_00517760(&q);
    f32 d = func_0098D2F0(s);
    s->fDB4 = s->fDB4 + d;
    switch (s->uDB0) {
    case 0: func_00517780(&q, (s32)(182.0444336f * d), 0.0f, 1.0f, 0.0f); break;
    case 1: func_00517780(&q, (s32)(182.0444336f * -d), 0.0f, 1.0f, 0.0f); break;
    }
    func_00516E70(s->u530, &q, s->u530);
    func_00516EF0(s->u530, s->u530);
}
