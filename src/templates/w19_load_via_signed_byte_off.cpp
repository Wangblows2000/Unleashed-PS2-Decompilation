// Family template: return *(s32*)(self + *(s8*)(self+@N0@) + @N1@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    return *(s32*)(self + *(s8*)(self + @N0@) + @N1@);
}
