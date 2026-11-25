// Family template: stores its word arguments at +@N0@ and +@N1@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, u32 a, u32 b) {
    *(u32*)(self + @N0@) = a;
    *(u32*)(self + @N1@) = b;
}
