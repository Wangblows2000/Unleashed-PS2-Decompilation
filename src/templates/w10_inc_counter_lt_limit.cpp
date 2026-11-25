// Family template: returns ++counter < limit (counter at +@N0@, limit at +@N1@). Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    return ++*(s32*)(self + @N0@) < *(s32*)(self + @N1@);
}
