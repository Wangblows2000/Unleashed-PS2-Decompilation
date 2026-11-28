// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A0@;
extern void* D_@A1@;
extern "C" void func_@SELF@(void* p0) {
    if ((u32)p0 == (u32)(void*)1) {
        D_@A0@ = (void*)32;
        D_@A1@ = (void*)(-1);
    } else {
        D_@A0@ = (void*)0;
        D_@A1@ = (void*)(-33);
    }
    return;
}
