// Family template: `const T& r = func_@A0@(self); func_@A1@(r.a, r.b, self, 2);` -- an 8-byte result returned through
// the hidden pointer, then passed on as two words. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_PAIR8
#define DEF_W12_PAIR8
struct W12Pair8 { u32 a; u32 b; };
#endif
extern "C" W12Pair8 func_@A0@(void* self);
extern "C" void func_@A1@(u32 a, u32 b, void* self, s32 n);
extern "C" void func_@SELF@(void* self) {
    const W12Pair8& r = func_@A0@(self);
    func_@A1@(r.a, r.b, self, 2);
}
