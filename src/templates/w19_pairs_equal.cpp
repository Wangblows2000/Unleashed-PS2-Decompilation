// Family template: two word pairs of the same object both equal -> 1 else 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    if (*(s32*)(self + @N0@) == *(s32*)(self + @N1@) && *(s32*)(self + @N2@) == *(s32*)(self + @N3@)) return 1;
    return 0;
}
