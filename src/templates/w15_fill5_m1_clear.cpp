// Family template: sets five words of an array at +@N0@ to -1 (constant-trip loop, not rotated) and clears the
// word at +@N1@. Hand-written from ENM_DAY 0x00930790; field roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    for (u32 i = 0; i < 5; i++) {
        *(s32*)(self + i * 4 + @N0@) = -1;
    }
    *(s32*)(self + @N1@) = 0;
}
