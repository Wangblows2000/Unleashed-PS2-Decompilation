// Family template: returns whether the u8 at +@N0@ differs from @N1@ (xori + sltu). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(u8* self) {
    return *(self + @N0@) != @N1@;
}
