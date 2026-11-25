// Family template: returns whether the word at +@N0@ equals -1 (not + sltiu). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(u8* self) {
    return *(s32*)(self + @N0@) == -1;
}
