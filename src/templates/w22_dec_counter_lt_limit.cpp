// Family template: if (c > 0) { c--; if (c < limit) return true; } return false; c at +N1, limit at +N0 (bool).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(u8* self) {
    if (*(s32*)(self + @N1@) > 0) {
        (*(s32*)(self + @N1@))--;
        if (*(s32*)(self + @N1@) < *(s32*)(self + @N0@)) return true;
    }
    return false;
}
