// Family template: address of the last word element: begin + (count - 1) * 4 (begin at +@N0@, count at +@N1@).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(u8* self) {
    s32 c = *(s32*)(self + @N1@);
    u8* b = *(u8**)(self + @N0@);
    return b + (c - 1) * 4;
}
