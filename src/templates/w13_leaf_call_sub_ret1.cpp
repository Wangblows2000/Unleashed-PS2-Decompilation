// Family template: calls func_@A0@(this + @N0@) and returns 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" s32 func_@SELF@(u8* self) {
    func_@A0@(self + @N0@);
    return 1;
}
