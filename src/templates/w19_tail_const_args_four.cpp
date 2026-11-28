// Family template: tail call func_@A0@(@N0@, 0, 0, 0). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(s32 a, s32 b, s32 c, s32 d);
extern "C" void func_@SELF@(void) {
    func_@A0@(@N0@, 0, 0, 0);
}
