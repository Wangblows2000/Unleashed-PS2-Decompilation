// Family template: address of element i (48-byte records) of the array at +@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(u8* self, s32 i) {
    return self + i * 48 + @N0@;
}
