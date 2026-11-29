#include "common.h"
struct S528400 { char pad[0x30]; s32 w30; u32 w34; u32 w38; char pad3C[8]; s32 w44; char pad48[4]; u32 w4C; };
extern "C" u32 D_0089C184[];
extern "C" s32 func_00535DC0(S528400*);
struct T528400 { s32 a, b; };
extern "C" void func_00535E10(T528400*, S528400*, s32);
extern "C" void func_00535EA0(S528400*, u32, s32);
extern "C" void func_00535080(void*, void**, S528400*, s32, u32);
extern "C" void func_00534AB0(void*, void**, S528400*, s32, u32);
extern "C" s32 func_00528400(S528400* s, u32 n, void* buf) {
    void* p;
    s32 r = 1;
    if (s->w4C & 0x600) return 0;
    if (s->w4C & 0x100) r = -1;
    if (n + s->w38 > D_0089C184[0]) return -2;
    if (func_00535DC0(s)) {
        T528400 t;
        func_00535E10(&t, s, s->w44);
        func_00535EA0(s, n, t.a);
    } else {
        func_00535EA0(s, n, 0);
    }
    p = buf;
    if (s->w4C & 0x4000) func_00535080(buf, &p, s, s->w30, n);
    else func_00534AB0(buf, &p, s, s->w30, n);
    s->w34 = n;
    s->w4C |= 0x100;
    return r;
}
