// Family template: return func_@A0@(*(s32*)(self+@N0@)) != 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(s32 a);
extern "C" s32 func_@SELF@(u8* self) {
    return func_@A0@(*(s32*)(self + @N0@)) != 0;
}
