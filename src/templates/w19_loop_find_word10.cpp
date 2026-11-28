// Family template: for (u32 i = 0; i < 10; i++) if (*(s32*)(self + @N0@ + i * 4) == a) return 1; return 0. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self, s32 a) {
    u32 i;
    for (i = 0; i < 10; i++) {
        if (*(s32*)(self + @N0@ + i * 4) == a) return 1;
    }
    return 0;
}
