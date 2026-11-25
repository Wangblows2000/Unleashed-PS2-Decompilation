// Family template: tail call func_@A0@(0, @N0@, 1, 0). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u32 id, s32 a, s32 b, s32 c);
extern "C" void func_@SELF@() {
    func_@A0@(0, @N0@, 1, 0);
}
