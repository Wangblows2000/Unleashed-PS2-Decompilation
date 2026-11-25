// Family template: `func_@A0@(this, &a, &b); return this;` with two unused word-sized out values on the stack.
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* self, u32* a, u32* b);
extern "C" void* func_@SELF@(void* self) {
    u32 a;
    u32 b;
    func_@A0@(self, &a, &b);
    return self;
}
