#include "common.h"
struct M { f32 m[16]; };
struct E { M m; int a; f32 b; char pad[8]; };
struct S { char pad[0x10]; E e[1]; };
extern "C" void func_001FA490(M* d, const M* s);
extern "C" int func_00680488();
extern "C" M D_007C2DE0;
extern "C" s32 D_00804360[];
extern "C" void func_004CD160(S* s, int i) {
    func_001FA490(&s->e[i].m, &D_007C2DE0);
    s->e[i].a = -1;
    s->e[i].b = D_00804360[func_00680488() % 5];
}
