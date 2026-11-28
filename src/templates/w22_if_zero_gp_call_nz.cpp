// Family template: return (u8)(*(u32*)(this+N0) == 0 && func_@A0@(D_@A1@) != 0) as int. D_@A1@ is a $gp word.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 D_@A1@;
extern "C" u32 func_@A0@(u32 a);
extern "C" s32 func_@SELF@(u8* self) {
    return (u8)(!*(u32*)(self + @N0@) && func_@A0@(D_@A1@) != 0);
}
