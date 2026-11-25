// Family template: stores b in the u8 at +@N0@ and clears the u8 at +@N1@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, u8 b) {
    *(self + @N0@) = b;
    *(self + @N1@) = 0;
}
