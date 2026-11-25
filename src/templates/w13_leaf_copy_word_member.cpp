// Family template: copies the word at +@N0@ to +@N1@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(u32*)(self + @N1@) = *(u32*)(self + @N0@);
}
