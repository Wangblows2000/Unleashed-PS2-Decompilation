// Family template: if (*(u8*)(self+@N0@)) return 0; func_@A0@(self, c); return 1 (a1 = c). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* self, s32 c);
extern "C" s32 func_@SELF@(u8* self, s32 b, s32 c) {
    if (!*(u8*)(self + @N0@)) {
        func_@A0@(self, c);
        return 1;
    }
    return 0;
}
