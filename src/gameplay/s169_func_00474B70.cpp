#include "common.h"
struct A { f32 v[6]; };
struct S { char pad[0x364]; f32 f364; char pad2[0x5AC - 0x368]; s32 i; };
extern "C" void func_00474B70(S* s, A a) {
    s->f364 = a.v[s->i];
}
