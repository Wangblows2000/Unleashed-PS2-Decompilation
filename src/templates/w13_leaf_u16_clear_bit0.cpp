// Family template: clears bit 0 of the u16 at +@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(u16*)(self + @N0@) &= ~1;
}
