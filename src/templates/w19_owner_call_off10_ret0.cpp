// Family template: func_@A0@(*(void**)(self+@N0@), b + 16); return 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* o, void* p);
extern "C" s32 func_@SELF@(u8* self, u8* b) {
    func_@A0@(*(void**)(self + @N0@), b + 16);
    return 0;
}
