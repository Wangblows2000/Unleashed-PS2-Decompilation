// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern u8 D_@A1@[];
extern u8 D_@A2@[];
extern u8 D_@A3@[];
extern "C" void func_@SELF@(f32 pf0, f32 pf1, f32 pf2, f32 pf3) {
    *(f32*)D_@A0@ = pf0;
    *(f32*)D_@A1@ = pf1;
    *(f32*)D_@A2@ = pf2;
    *(f32*)D_@A3@ = pf3;
    return;
}
