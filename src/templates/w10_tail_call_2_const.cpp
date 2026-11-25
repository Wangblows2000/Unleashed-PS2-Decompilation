// Family template: tail call func_@A0@(a, 2, 0x010003E8). Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, s32 b, u32 c);
extern "C" void func_@SELF@(void* a) {
    func_@A0@(a, 2, 0x010003E8);
}
