// Family template: returns whether bit n (u16 argument) of the u16 at +@N0@ is set. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(u8* self, u16 n) {
    return (*(u16*)(self + @N0@) & (1 << n)) != 0;
}
