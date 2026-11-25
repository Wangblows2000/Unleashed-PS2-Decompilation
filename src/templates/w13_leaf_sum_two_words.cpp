// Family template: returns the sum of the words at +@N0@ and +@N1@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    return *(s32*)(self + @N0@) + *(s32*)(self + @N1@);
}
