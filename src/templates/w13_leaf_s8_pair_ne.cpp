// Family template: returns whether the s8 at +@N0@ differs from the s8 at +@N1@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(u8* self) {
    return *(s8*)(self + @N0@) != *(s8*)(self + @N1@);
}
