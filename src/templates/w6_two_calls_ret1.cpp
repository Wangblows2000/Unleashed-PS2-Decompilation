// Family template: func_@A0@(this + @N0@, arg->m@N1@); func_@A1@(this + @N2@, arg); return 1.
// Meanings unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* a, void* b);
extern "C" void func_@A1@(void* a, void* b);
extern "C" s32 func_@SELF@(u8* self, u8* arg) {
    func_@A0@(self + @N0@, *(void**)(arg + @N1@));
    func_@A1@(self + @N2@, arg);
    return 1;
}
