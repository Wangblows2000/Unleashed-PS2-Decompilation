// Family template: address of element i (8-byte records) of the array pointed to at +@N0@. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(u8* self, s32 i) {
    return *(u8**)(self + @N0@) + i * 8;
}
