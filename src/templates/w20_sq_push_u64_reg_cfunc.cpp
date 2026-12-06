// Family template: Squirrel-glue constructor-like helper (names TENTATIVE): L = *(void**)self; func_@A0@(L, unaligned
// u64 at self+0xC); func_@A1@(L, b, -1); a 4-byte value copied into func_@A2@(L, 4)'s block by func_@A3@;
// registers C function func_@A4@ (func_@A5@(L, f, 1)); func_@A6@(L, -3, 0); func_@A7@(L); returns self.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* L, u64 v);
extern "C" void func_@A1@(void* L, int a, int b);
extern "C" void* func_@A2@(void* L, int n);
extern "C" void func_@A3@(void* d, void* s, int n);
extern "C" void func_@A5@(void* L, void* f, int n);
extern "C" void func_@A6@(void* L, int a, int b);
extern "C" void func_@A7@(void* L);
extern "C" void func_@A4@();
extern "C" u8* func_@SELF@(u8* self, int a, int b) {
    void* L = *(void**)self;
    func_@A0@(L, *(u64*)(self + 0xC));
    func_@A1@(L, b, -1);
    int tmp = a;
    func_@A3@(func_@A2@(L, 4), &tmp, 4);
    func_@A5@(L, (void*)func_@A4@, 1);
    func_@A6@(L, -3, 0);
    func_@A7@(L);
    return self;
}
