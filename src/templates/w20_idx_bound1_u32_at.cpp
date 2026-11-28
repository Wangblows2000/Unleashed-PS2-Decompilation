// Family template: u32 result = (i >= 0 && i < 1) ? ((u32*)(self + @N0@))[i] : 0.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 func_@SELF@(u8* self, int i) {
    if (i >= 0 && i < 1) return ((u32*)(self + @N0@))[i];
    return 0;
}
