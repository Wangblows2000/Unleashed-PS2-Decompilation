// Family template: tail call func_@A0@(a, b, @N0@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, void* b, s32 k);
extern "C" void func_@SELF@(void* a, void* b) {
    func_@A0@(a, b, @N0@);
}
