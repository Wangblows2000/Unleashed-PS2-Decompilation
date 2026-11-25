// Family template: returns (word at +@N0@ >> 16) & @N1@ (bit-field read). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 func_@SELF@(u8* self) {
    return (*(u32*)(self + @N0@) >> 16) & @N1@;
}
