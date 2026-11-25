// Family template: returns whether bit 0 of the u16 at +@N0@ is set. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(u8* self) {
    return (*(u16*)(self + @N0@) & 1) != 0;
}
