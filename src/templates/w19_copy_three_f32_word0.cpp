// Family template: copy a word then two f32 from b to self (offsets 0,4,8); return self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(u8* self, u8* b) {
    s32 v = *(s32*)b;
    *(s32*)self = v;
    *(f32*)(self + 4) = *(f32*)(b + 4);
    *(f32*)(self + 8) = *(f32*)(b + 8);
    return self;
}
