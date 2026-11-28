// Family template: if (*(s32*)(self+@N0@)) return *(s32*)(self+@N1@); return -1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    if (*(s32*)(self + @N0@)) return *(s32*)(self + @N1@);
    return -1;
}
