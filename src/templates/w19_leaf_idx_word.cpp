// Family template: returns the word at +@N0@ + 4*i of the object. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self, s32 i) {
    return ((s32*)(self + @N0@))[i];
}
