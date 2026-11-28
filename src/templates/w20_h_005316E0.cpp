// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern u8 D_@A1@[];
extern u8 D_@A2@[];
extern u8 D_@A3@[];
extern "C" void func_@SELF@(void* p0, f32 pf0, f32 pf1, f32 pf2) {
    *(u32*)D_@A0@ = (u32)p0;
    *(f32*)D_@A1@ = pf0;
    *(f32*)D_@A2@ = pf1;
    *(f32*)D_@A3@ = pf2;
    return;
}
