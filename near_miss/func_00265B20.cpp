// near miss: 14/27, saved-register assignment of params (s0 should hold a0)
#include "common.h"
extern "C" void func_0067ECC8(void*, s32, u32);
extern "C" void func_00517E30(void*, void*);
extern "C" void func_00517760(void*);
struct S { u32 n0; s32 n4; char m8[0xC]; char m14[4]; };
extern "C" void func_00265B20(S* s, u32 n, s32 b, void* c) {
    func_0067ECC8(s, 0, n);
    s->n0 = n;
    s->n4 = b;
    func_00517E30(s->m8, c);
    func_00517760(s->m14);
}
