// Family template: if (*(u8*)(self+@N0@)) return *(s32*)(self+@N1@); return 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    if (*(u8*)(self + @N0@) == 0) return 0;
    return *(s32*)(self + @N1@);
}
