#include "common.h"
struct R { s32 a; s32 b; };
struct S { u8 p0[0x520]; u8 u520[0x10]; u8 p1[0x1040 - 0x530]; u8 u1040[0x10]; u8 p2[0x108C - 0x1050]; u8 u108C[4]; s32 w1090; R* w1094; };
extern "C" s32 func_002C5C30(void*, s32, s32, s32);
extern "C" s32 func_002C5D30(void*, void*, f32, s32, s32);
extern "C" void func_0098CBC0(void*, R*, s32, R*);
extern "C" void func_00989590(S* s, void* h, s32 mode, s32 b, void* p) {
    s32 id = 0;
    switch (mode) {
    case 0: id = func_002C5C30(h, 0, 0, 0); break;
    case 1: p = s->u520; break;
    case 2: p = s->u1040; break;
    }
    if (mode != 0) id = func_002C5D30(h, p, 0.0f, 0, 0);
    if (b == -1) return;
    if (id == -1) return;
    R r = {0, 0};
    r.a = id;
    r.b = b;
    func_0098CBC0(s->u108C, s->w1094 + s->w1090, 1, &r);
}
