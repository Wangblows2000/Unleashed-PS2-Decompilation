// Family template: returns whether the u8 at +@N0@ equals 0 (xor with $zero + sltiu). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(u8* self) {
    return *(self + @N0@) == 0;
}
