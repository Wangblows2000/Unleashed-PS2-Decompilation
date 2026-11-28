// Family template: copies bytes 0..2 and the word at +4 from b to a; returns a. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Rec_@SELF@ { u8 b0, b1, b2; u8 pad; s32 w; };
extern "C" W19Rec_@SELF@* func_@SELF@(W19Rec_@SELF@* a, const W19Rec_@SELF@* b) {
    a->b0 = b->b0; a->b1 = b->b1; a->b2 = b->b2; a->w = b->w;
    return a;
}
