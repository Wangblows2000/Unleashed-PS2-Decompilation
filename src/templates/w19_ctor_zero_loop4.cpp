// Family template: six zero stores, a = b, then four-word zero loop at +0x18; return self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32* func_@SELF@(s32* self, s32 a) {
    s32 i;
    self[3] = 0;
    self[4] = 0;
    self[5] = 0;
    self[0] = a;
    self[2] = 0;
    self[1] = 0;
    for (i = 0; i < 4; i++) self[6 + i] = 0;
    return self;
}
