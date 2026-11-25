// Family template: stores the word at +@N0@ into the u16 at +@N1@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(u16*)(self + @N1@) = *(u32*)(self + @N0@);
}
