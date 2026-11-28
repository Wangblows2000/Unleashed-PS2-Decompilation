// Family template: message handler: writes 0 to the reply byte (*(msg + 0x10)) when both words +@N0@ and
// +@N1@ are set, otherwise 1; returns 1. Hand-written from ENM_DAY 0x008FC130; roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self, u8* msg) {
    if (*(u32*)(self + @N0@) && *(u32*)(self + @N1@)) {
        **(u8**)(msg + 0x10) = 0;
    } else {
        **(u8**)(msg + 0x10) = 1;
    }
    return 1;
}
