// Family template: returns the word at +@N0@, or -1 when it is negative. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    s32 v = *(s32*)(self + @N0@);
    if (v < 0) v = -1;
    return v;
}
