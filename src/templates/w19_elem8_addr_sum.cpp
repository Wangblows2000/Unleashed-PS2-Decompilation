// Family template: address of 8-byte element (count at +@N1@ plus i) of the array at +@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(u8* self, s32 i) {
    s32 c = *(s32*)(self + @N1@);
    u8* b = *(u8**)(self + @N0@);
    return b + (c + i) * 8;
}
