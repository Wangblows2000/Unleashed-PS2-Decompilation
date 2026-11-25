// Family template: byte +@N0@ = 2, byte +@N2@ = 0, word +@N3@ = 0; return 1.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    self[@N0@] = 2;
    self[@N2@] = 0;
    *(u32*)(self + @N3@) = 0;
    return 1;
}
