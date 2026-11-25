// Family template: `func_@A0@(a, D_@A1@, -1); return 1;` (D_@A1@: constant data such as a name string).
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, const void* data, s32 n);
extern u8 D_@A1@[];
extern "C" s32 func_@SELF@(void* a) {
    func_@A0@(a, D_@A1@, -1);
    return 1;
}
