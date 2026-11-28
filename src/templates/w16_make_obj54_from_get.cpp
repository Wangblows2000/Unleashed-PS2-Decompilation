// Family template: s = func_@A0@(); null -> 0; otherwise p = func_@A1@(0x54) (allocation) and, when non-null,
// return func_@A2@(p, s) (constructor returning this); null allocation returns 0. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@();
extern "C" void* func_@A1@(u32 n);
extern "C" void* func_@A2@(void* p, void* s);
extern "C" void* func_@SELF@() {
    void* s = func_@A0@();
    if (!s) return 0;
    void* p = func_@A1@(0x54);
    if (p) p = func_@A2@(p, s);
    return p;
}
