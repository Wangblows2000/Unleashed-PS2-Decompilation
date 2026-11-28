// Family template: return *(s32*)(begin + (count - 1) * 4), begin at +@N0@, count at +@N1@. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    s32 c = *(s32*)(self + @N1@);
    u8* b = *(u8**)(self + @N0@);
    return *(s32*)(b + (c - 1) * 4);
}
