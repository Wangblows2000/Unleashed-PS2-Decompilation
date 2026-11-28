// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A0@;
extern void* D_@A1@;
extern "C" void func_@SELF@() {
    void* t1 = D_@A0@;
    void* t2 = *(void**)((u8*)t1 + 4);
    void* t3 = *(void**)((u8*)t1 + 8);
    void* t4 = *(void**)((u8*)(void*)((u32)t3 + (u32)(void*)((u32)t2 << 2)) + -4);
    D_@A1@ = t4;
    return;
}
