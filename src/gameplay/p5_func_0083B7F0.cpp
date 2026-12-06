#include "common.h"
extern char D_00880E30[];
extern char D_00880E3C[];
extern char D_00880E20[];
extern char D_007C7200[];
extern "C" void func_00237180(void);
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_00237260(void*);
extern "C" void func_00539F80(void*, void (*)(void), void*);
struct S { char pad[0x18]; u8 a; u8 b; s32 c; u8 d; void init() { func_00237260(this); func_000DCC90(D_00880E3C, D_007C7200); a = 0; b = 0; c = 0; d = 0; } };
extern "C" void func_0083B7F0(void) { S* p = (S*)D_00880E30; p->init(); func_00539F80(p, func_00237180, D_00880E20); }
