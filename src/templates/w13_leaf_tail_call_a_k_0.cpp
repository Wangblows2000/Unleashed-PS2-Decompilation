// Family template: tail call func_@A0@(a, @N0@, 0). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, s32 b, s32 c);
extern "C" void func_@SELF@(void* a) {
    func_@A0@(a, @N0@, 0);
}
