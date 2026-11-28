// Family template: return (*(u8*)(self+@N0@) & 1) != 0 via nested bool. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    return (((*(u8*)(self + @N0@) & 1) != 0) != 0);
}
