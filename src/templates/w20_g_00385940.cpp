// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@();
extern "C" void func_@SELF@() {
    void* r1 = func_@A0@();
    *(u32*)((u8*)r1 + 2604) = (u32)(void*)0;
    *(u32*)((u8*)r1 + 2580) = (u32)(void*)0;
}
