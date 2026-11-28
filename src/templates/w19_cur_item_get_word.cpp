// Family template: item = ((u8**)*(s32*)(self+@N0@))[*(s32*)(self+@N1@)]; return *(s32*)(item+0x38). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    u8* item = ((u8**)*(s32*)(self + @N0@))[*(s32*)(self + @N1@)];
    return *(s32*)(item + 0x38);
}
