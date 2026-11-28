// Family template: clears words at +@N0@, +@N1@, +@N2@; returns self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(u8* self) {
    *(s32*)(self + @N0@) = 0;
    *(s32*)(self + @N1@) = 0;
    *(s32*)(self + @N2@) = 0;
    return self;
}
