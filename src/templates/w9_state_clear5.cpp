// Family template (TENTATIVE): func_@A0@(state) (result unused); state words +0x80, +0x60, +0x84, +0x88, +0x8C = 0.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* state);
extern "C" void func_@SELF@(u8* state) {
    func_@A0@(state);
    *(u32*)(state + 0x80) = 0;
    *(u32*)(state + 0x60) = 0;
    *(u32*)(state + 0x84) = 0;
    *(u32*)(state + 0x88) = 0;
    *(u32*)(state + 0x8C) = 0;
}
