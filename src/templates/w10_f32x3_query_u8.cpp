// Family template: returns (u8)func_@A0@(f32 at +@N0@, f32 at +@N1@, f32 at +@N2@) (callee result truncated to
// u8, returned as int). Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(f32 a, f32 b, f32 c);
extern "C" s32 func_@SELF@(u8* self) {
    return (u8)func_@A0@(*(f32*)(self + @N0@), *(f32*)(self + @N1@), *(f32*)(self + @N2@));
}
