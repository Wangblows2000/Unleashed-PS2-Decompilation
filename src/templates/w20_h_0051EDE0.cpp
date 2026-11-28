// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A0@;
extern void* D_@A1@;
extern u8 D_@A2@[];
extern u8 D_@A3@[];
extern "C" void* func_@SELF@(void* p0) {
    *(u32*)D_@A2@ = (u32)(void*)(-1);
    D_@A0@ = p0;
    *(u32*)D_@A3@ = (u32)(void*)(-1);
    D_@A1@ = (void*)1;
    return (void*)1;
}
