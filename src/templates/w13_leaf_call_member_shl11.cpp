// Family template: returns func_@A0@(word at +@N0@) << 11. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(u32 a);
extern "C" s32 func_@SELF@(u8* self) {
    return func_@A0@(*(u32*)(self + @N0@)) << 11;
}
