// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(f32, f32, f32, f32);
extern u8 D_@A1@[];
extern u8 D_@A2@[];
extern u8 D_@A3@[];
extern u8 D_@A4@[];
extern "C" void* func_@SELF@(f32 pf0, f32 pf1, f32 pf2) {
    *(f32*)D_@A1@ = pf0;
    *(f32*)D_@A2@ = pf1;
    *(f32*)D_@A3@ = pf2;
    f32 f1 = *(f32*)D_@A4@;
    return func_@A0@(pf0, pf1, pf2, f1);
}
