// Family template: returns func_@A0@(*this) + @N0@ (as an address). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@A0@(u32 a);
extern "C" u8* func_@SELF@(u32* self) {
    return func_@A0@(*self) + @N0@;
}
