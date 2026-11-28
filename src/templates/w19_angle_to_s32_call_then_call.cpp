// Family template: T t; f(&t, (int)(65536/(2*pi) * x)); g(self, self, &t). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19T_@SELF@ { u8 d[0x40]; };
extern "C" void func_@A0@(W19T_@SELF@* t, int n);
extern "C" void func_@A1@(void* a, void* b, W19T_@SELF@* c);
extern "C" void func_@SELF@(void* self, f32 f) {
    W19T_@SELF@ t;
    func_@A0@(&t, (int)(10430.3779296875f * f));
    func_@A1@(self, self, &t);
}
