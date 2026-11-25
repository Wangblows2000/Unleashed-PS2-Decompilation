// Family template: `if (!func_@A0@(this)) func_@A1@(this+@N0@, @N1@, @N2@, 0, 0);` Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* self);
extern "C" void func_@A1@(void* sub, s32 a, s32 b, s32 c, s32 d);
extern "C" void func_@SELF@(u8* self) {
    if (!func_@A0@(self)) {
        func_@A1@(self + @N0@, @N1@, @N2@, 0, 0);
    }
}
