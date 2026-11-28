// Family template: if (*(s32*)(self+@N0@) == @N1@) { *(s32*)(self+@N2@) = @N3@; return 1; } return 0. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    if (*(s32*)(self + @N0@) == @N1@) {
        *(s32*)(self + @N2@) = @N3@;
        return 1;
    }
    return 0;
}
