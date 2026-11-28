// Family template: clears six words at +@N0@, +@N1@, +@N2@, +@N3@, +@N4@, +@N5@ (in this order). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(s32*)(self + @N0@) = 0;
    *(s32*)(self + @N1@) = 0;
    *(s32*)(self + @N2@) = 0;
    *(s32*)(self + @N3@) = 0;
    *(s32*)(self + @N4@) = 0;
    *(s32*)(self + @N5@) = 0;
}
