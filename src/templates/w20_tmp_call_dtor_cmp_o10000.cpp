// Family template: tmp = func_@A0@(); func_@A1@(self, tmp, &x); func_@A2@(tmp, -1); return x == *(int*)(self + 0x10000 + (s16)@N0@).
// Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* t);
extern "C" void func_@A1@(u8* o, void* t, int* x);
extern "C" void func_@A2@(void* t, int a);
extern "C" int func_@SELF@(u8* o) {
    u8 t[0xC];
    int x;
    func_@A0@(t);
    func_@A1@(o, t, &x);
    func_@A2@(t, -1);
    return x == *(int*)(o + 0x10000 + (s16)@N0@);
}
