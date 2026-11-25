// Family template: returns whether (u8 at +@N0@) & @N1@ is non-zero. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(u8* self) {
    return (u8)(*(self + @N0@) & @N1@) != 0;
}
