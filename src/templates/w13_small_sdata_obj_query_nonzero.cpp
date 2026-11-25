// Family template: returns whether func_@A1@(func_@A0@(&D_@A2@), @N0@) is non-zero (D_@A2@ is a small-data object).
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u32 D_@A2@;
extern "C" void* func_@A0@(void* p);
extern "C" u32 func_@A1@(void* p, s32 k);
extern "C" bool func_@SELF@() {
    return func_@A1@(func_@A0@(&D_@A2@), @N0@) != 0;
}
