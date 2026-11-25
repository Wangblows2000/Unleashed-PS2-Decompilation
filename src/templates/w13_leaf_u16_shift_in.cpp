// Family template: moves the u16 at +@N0@ to +@N1@ and stores b at +@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, u16 b) {
    *(u16*)(self + @N1@) = *(u16*)(self + @N0@);
    *(u16*)(self + @N0@) = b;
}
