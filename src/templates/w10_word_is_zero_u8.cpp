// Family template: returns (u8)(word at +@N0@ == 0) as int. Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    return (u8)!*(s32*)(self + @N0@);
}
