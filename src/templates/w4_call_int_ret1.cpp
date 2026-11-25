// Family template: `func_@A0@(a, @N0@); return 1;` Real names and types unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, s32 v);
extern "C" s32 func_@SELF@(void* a) {
    func_@A0@(a, @N0@);
    return 1;
}
