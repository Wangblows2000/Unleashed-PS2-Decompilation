// Family template: returns element i of the word array pointed to by the word at +@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 func_@SELF@(u8* self, s32 i) {
    return (*(u32**)(self + @N0@))[i];
}
