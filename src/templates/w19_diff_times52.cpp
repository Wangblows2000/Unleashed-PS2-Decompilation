// Family template: return (*(s32*)(self+@N0@) - *(s32*)(self+@N1@)) * 52. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    return (*(s32*)(self + @N0@) - *(s32*)(self + @N1@)) * 52;
}
