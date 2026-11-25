// Family template: if the optional out pointer c is set, clears *c; then tail call func_@A0@(a, *b, c). Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, u32 b, u32* c);
extern "C" void func_@SELF@(void* a, u32* b, u32* c) {
    if (c) *c = 0;
    func_@A0@(a, *b, c);
}
