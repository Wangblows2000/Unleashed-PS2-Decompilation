// Family template (TENTATIVE): func_@A0@(state) (result unused); state words +0x5C = 1, +0x60 = 0, +0x64 = 0,
// +0x68 = 0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* state);
extern "C" void func_@SELF@(u8* state) {
    func_@A0@(state);
    *(u32*)(state + 0x5C) = 1;
    *(u32*)(state + 0x60) = 0;
    *(u32*)(state + 0x64) = 0;
    *(u32*)(state + 0x68) = 0;
}
