// Family template: `u8* p = **b; if (p) func_@A0@(a, p + @N0@); else func_@A1@(a, b);` Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, void* p);
extern "C" void func_@A1@(void* a, u8*** b);
extern "C" void func_@SELF@(void* a, u8*** b) {
    u8* p = **b;
    if (p) {
        func_@A0@(a, p + @N0@);
    } else {
        func_@A1@(a, b);
    }
}
