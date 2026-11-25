// Family template: tail call func_@A0@(@N0@, a, @N1@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(s32 x, void* a, s32 y);
extern "C" void func_@SELF@(void* a) {
    func_@A0@(@N0@, a, @N1@);
}
