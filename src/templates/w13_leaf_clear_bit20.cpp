// Family template: clears bit 0x20 of the word at +@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(u32*)(self + @N0@) &= ~0x20;
}
