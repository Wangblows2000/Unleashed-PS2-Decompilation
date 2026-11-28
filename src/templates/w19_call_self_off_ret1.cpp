// Family template: func_@A0@(self, self + @N0@); return 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, void* b);
extern "C" s32 func_@SELF@(u8* self) {
    func_@A0@(self, self + @N0@);
    return 1;
}
