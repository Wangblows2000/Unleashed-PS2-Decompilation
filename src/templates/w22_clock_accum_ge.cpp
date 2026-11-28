// Family template: this->fN0 += func_@A0@(1.0f); return (u8)(this->fN0 >= this->fN1) as int.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@A0@(f32 a);
extern "C" s32 func_@SELF@(u8* self) {
    f32 v = *(f32*)(self + @N0@) + func_@A0@(1.0f);
    *(f32*)(self + @N0@) = v;
    return (u8)(v >= *(f32*)(self + @N1@));
}
