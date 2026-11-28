// Family template: returns *(f32*)(p+@N1@) - *(f32*)(p+@N2@), p = *(u8**)(self+@N0@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@SELF@(u8* self) {
    u8* p = *(u8**)(self + @N0@);
    return *(f32*)(p + @N1@) - *(f32*)(p + @N2@);
}
