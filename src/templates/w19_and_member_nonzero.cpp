// Family template: returns (word at +@N0@ & mask) != 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self, u32 mask) {
    return (*(u32*)(self + @N0@) & mask) != 0;
}
