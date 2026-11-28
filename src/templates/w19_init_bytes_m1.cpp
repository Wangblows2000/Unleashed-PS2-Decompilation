// Family template: a->w = -1; a->b2 = 0; a->b0 = 0; a->b1 = 0; returns a. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Rec_@SELF@ { u8 b0, b1, b2; u8 pad; s32 w; };
extern "C" W19Rec_@SELF@* func_@SELF@(W19Rec_@SELF@* a) {
    a->w = -1; a->b2 = 0; a->b0 = 0; a->b1 = 0;
    return a;
}
