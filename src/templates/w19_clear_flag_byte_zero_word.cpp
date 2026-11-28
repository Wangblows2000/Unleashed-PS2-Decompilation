// Family template: two zero bytes and three zero words in self; return self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(u8* self) {
    *(u8*)(self + @N0@) = 0;
    *(u8*)(self + @N1@) = 0;
    *(s32*)(self + @N2@) = 0;
    *(s32*)(self + @N3@) = 0;
    *(s32*)(self + @N4@) = 0;
    return self;
}
