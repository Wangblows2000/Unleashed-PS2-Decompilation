// Family template: returns *(u8**)(*(u8**)(self+@N0@) + @N1@) + i * 144. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(u8* self, s32 i) {
    u8* o = *(u8**)(self + @N0@);
    return *(u8**)(o + @N1@) + i * 144;
}
