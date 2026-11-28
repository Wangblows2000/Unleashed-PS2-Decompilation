#include "common.h"
extern "C" void func_00527C90(int);
extern "C" void func_00527E60(f32, f32, f32, f32);
extern "C" void func_00527CE0(f32, f32, f32);
struct S { int a; char p[0x8]; f32 f0C, f10, f14; char q[4]; f32 f1C, f20, f24, f28; };
extern "C" void func_000DF3A0(S* s) {
    if (s->a == 0) { func_00527C90(0); return; }
    func_00527C90(0);
    func_00527E60(s->f24, s->f28, s->f1C, s->f20);
    func_00527CE0(s->f0C, s->f10, s->f14);
    func_00527C90(1);
    func_00527C90(1);
}
