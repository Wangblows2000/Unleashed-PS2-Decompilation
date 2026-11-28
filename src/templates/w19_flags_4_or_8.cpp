// Family template: returns (flags & 4) || (flags & 8), flags = word at +@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    u32 f = *(u32*)(self + @N0@);
    if (f & 4) return 1;
    return (f & 8) != 0;
}
