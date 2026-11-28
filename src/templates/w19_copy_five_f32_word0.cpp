// Family template: copy a word then four f32 from b to self (offsets 0,4,8,C,10); return self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(u8* self, u8* b) {
    s32 v = *(s32*)b;
    *(s32*)self = v;
    *(f32*)(self + 4) = *(f32*)(b + 4);
    *(f32*)(self + 8) = *(f32*)(b + 8);
    *(f32*)(self + 0xC) = *(f32*)(b + 0xC);
    *(f32*)(self + 0x10) = *(f32*)(b + 0x10);
    return self;
}
