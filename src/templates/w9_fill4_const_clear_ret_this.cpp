// Family template: words +0..+0xC = @N0@ (loop), word +0x10 = 0; return this.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32* func_@SELF@(s32* self) {
    s32 i;
    for (i = 0; i < 4; i++) {
        self[i] = @N0@;
    }
    self[4] = 0;
    return self;
}
