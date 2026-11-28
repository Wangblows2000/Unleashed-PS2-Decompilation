// Family template: return (*(u32*)(self+@N0@) < @N1@) ^ 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    return (*(u32*)(self + @N0@) < @N1@) ^ 1;
}
