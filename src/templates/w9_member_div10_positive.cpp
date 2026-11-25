// Family template: return (s32 at this+@N0@) / 10 > 0.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    return *(s32*)(self + @N0@) / 10 > 0;
}
