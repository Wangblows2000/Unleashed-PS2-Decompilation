// Family template: if func_@A0@(this) is zero returns 0; otherwise sets the 32-bit member at offset @N0@
// to 1, calls func_@A1@(this, D_@A2@) and returns 1. Meanings unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A2@[];
extern "C" s32 func_@A0@(void* self);
extern "C" void func_@A1@(void* self, void* p);
extern "C" s32 func_@SELF@(u8* self) {
    if (func_@A0@(self)) {
        *(s32*)(self + @N0@) = 1;
        func_@A1@(self, D_@A2@);
        return 1;
    }
    return 0;
}
