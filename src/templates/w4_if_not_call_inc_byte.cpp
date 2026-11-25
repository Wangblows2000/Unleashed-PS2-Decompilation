// Family template: `if (!func_@A0@(this+@N0@)) this->b@N1@++;` (u8 counter). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* sub);
extern "C" void func_@SELF@(u8* self) {
    if (!func_@A0@(self + @N0@)) {
        self[@N1@]++;
    }
}
