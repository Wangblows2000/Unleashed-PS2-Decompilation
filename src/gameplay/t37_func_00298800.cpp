#include "common.h"
struct A8 { s32 a, b; };
struct B64 { A8 e[8]; };
struct Src { A8 a; char pad[8]; B64 b; Src(const Src&); };
struct Obj {
    char pad0[0xF0];
    s32 unkF0;
    char pad1[0xC];
    A8 a;
    char pad2[8];
    B64 b;
    f32 unk150;
};
extern "C" void func_00298800(Obj* self, s32 v, Src s, f32 f) {
    self->unkF0 = 2;
    self->a = s.a;
    self->b = s.b;
    self->unk150 = f;
    self->a.a = 0;
    self->a.b = v;
}
