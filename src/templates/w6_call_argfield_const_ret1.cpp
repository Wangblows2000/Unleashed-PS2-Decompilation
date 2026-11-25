// Family template: func_@A0@(arg->m@N0@, @N1@); return 1. Meanings unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, s32 v);
extern "C" s32 func_@SELF@(void* self, u8* arg) {
    func_@A0@(*(void**)(arg + @N0@), @N1@);
    return 1;
}
