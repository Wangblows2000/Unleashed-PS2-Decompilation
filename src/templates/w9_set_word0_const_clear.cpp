// Family template: word +0 = @N0@ and word +@N1@ = 0 (initialiser).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u32* self) {
    self[0] = @N0@;
    *(u32*)((u8*)self + @N1@) = 0;
}
