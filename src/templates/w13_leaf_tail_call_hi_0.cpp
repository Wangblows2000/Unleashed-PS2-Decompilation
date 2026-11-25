// Family template: tail call func_@A0@(@N0@ << 16, 0). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u32 a, s32 b);
extern "C" void func_@SELF@() {
    func_@A0@((u32)@N0@ << 16, 0);
}
