// Family template: tail call func_@A0@(a, @N0@, 1, b). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u32 a, s32 b, s32 c, u32 d);
extern "C" void func_@SELF@(u32 a, u32 b) {
    func_@A0@(a, @N0@, 1, b);
}
