// Family template: returns whether the s8 at +@N0@ is not positive. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(u8* self) {
    return !(*(s8*)(self + @N0@) > 0);
}
