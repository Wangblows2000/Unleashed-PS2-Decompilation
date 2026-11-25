// Family template: returns whether the small-data word D_@A0@ equals 0 (xor with $zero + sltiu). Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern s32 D_@A0@;
extern "C" bool func_@SELF@() {
    return D_@A0@ == 0;
}
