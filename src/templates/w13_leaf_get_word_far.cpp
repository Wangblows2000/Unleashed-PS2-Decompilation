// Family template: returns the word at a large offset 0x10000 + (s16)@N0@ (lui/addu/lw). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 func_@SELF@(u8* self) {
    return *(u32*)(self + (0x10000 + (s16)@N0@));
}
