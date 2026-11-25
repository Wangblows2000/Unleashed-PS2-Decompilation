// Family template: returns the s32 result of func_@A0@(this->m@N0@) (float argument) truncated to u8. Meanings unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(f32 v);
extern "C" u8 func_@SELF@(u8* self) {
    return func_@A0@(*(f32*)(self + @N0@));
}
