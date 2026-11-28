// Family template: a[0] = b[0]; ((f32*)a)[1] = ((f32*)b)[1]; returns a (word then float). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32* func_@SELF@(s32* a, s32* b) {
    a[0] = b[0];
    ((f32*)a)[1] = ((f32*)b)[1];
    return a;
}
