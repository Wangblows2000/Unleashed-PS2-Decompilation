// Family template: tail call func_@A0@(0, @N0@ << 16, (s8)a). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(s32 a, u32 b, s8 c);
extern "C" void func_@SELF@(s32 a) {
    func_@A0@(0, (u32)@N0@ << 16, (s8)a);
}
