// Family template: *(f32*)a = *(f32*)b; returns a. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32* func_@SELF@(f32* a, f32* b) {
    *a = *b;
    return a;
}
