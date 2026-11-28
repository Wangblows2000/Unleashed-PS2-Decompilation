// Family template: `if (*(s32*)(self+@N0@) != 0 && *(s32*)(self+@N1@) != 0) return 1; return 0;`. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    if (*(s32*)(self + @N0@) != 0 && *(s32*)(self + @N1@) != 0) return 1;
    return 0;
}
