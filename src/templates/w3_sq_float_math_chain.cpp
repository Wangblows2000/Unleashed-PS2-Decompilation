// Family template: Squirrel-style native: reads float argument 2 (func_@A0@), passes it through
// func_@A1@ (f32 -> s32), func_@A2@ (s32 -> s32), func_@A3@ (s32 -> f32) and pushes the float result
// (func_@A4@); returns 1. Argument types of the middle functions are inferred from register use only.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" {
s32 func_@A0@(void* v, s32 idx, f32* out);
s32 func_@A1@(f32 x);
s32 func_@A2@(s32 x);
f32 func_@A3@(s32 x);
s32 func_@A4@(void* v, f32 x);
}
extern "C" s32 func_@SELF@(void* v) {
    f32 x;
    func_@A0@(v, 2, &x);
    func_@A4@(v, func_@A3@(func_@A2@(func_@A1@(x))));
    return 1;
}
