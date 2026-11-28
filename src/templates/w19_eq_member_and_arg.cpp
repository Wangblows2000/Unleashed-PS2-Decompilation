// Family template: return *(s32*)(self+@N0@) == b[0] && *(s32*)(self+@N1@) == c. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self, s32* b, s32 c) {
    s32 r = *(s32*)(self + @N0@) == b[0];
    if (r) r = *(s32*)(self + @N1@) == c;
    return r;
}
