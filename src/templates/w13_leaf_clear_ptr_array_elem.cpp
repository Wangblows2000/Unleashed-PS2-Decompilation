// Family template: clears element i of the word array pointed to by the word at +@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 i) {
    (*(u32**)(self + @N0@))[i] = 0;
}
