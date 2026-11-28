// Family template: copy a flagged handle (word, then second word via f32 load); bump the shared count when flag 0x8000000 is set. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32* func_@SELF@(s32* self, s32* b) {
    self[0] = b[0];
    *(f32*)(self + 1) = *(f32*)(b + 1);
    if (self[0] & 0x8000000) {
        s32* r = (s32*)self[1];
        r[1] = r[1] + 1;
    }
    return self;
}
