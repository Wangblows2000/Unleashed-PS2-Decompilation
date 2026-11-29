#include "common.h"
extern "C" s32 func_00552AF0(s32 a, s32 b, s32 c, s32 d);
extern s32 D_00872F58;
struct S { s32 p; s32 pad; unsigned sz:30; unsigned hi:2; };
extern "C" void func_0027C9C0(S* s) {
    if (!(*(volatile u32*)((char*)s + 8) & 0x80000000u)) func_00552AF0(D_00872F58, s->p, s->sz << 2, 0x16);
}
