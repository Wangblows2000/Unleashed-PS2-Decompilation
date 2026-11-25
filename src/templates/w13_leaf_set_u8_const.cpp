// Family template: stores the byte constant 1 at +@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(self + @N0@) = 1;
}
