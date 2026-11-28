// Family template: return self + @N0@ + a * 4. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(u8* self, s32 a) {
    return self + a * 4 + @N0@;
}
