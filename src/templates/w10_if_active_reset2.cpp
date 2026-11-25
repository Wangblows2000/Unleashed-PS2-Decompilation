// Family template: if the word at +@N0@ is set: func_@A0@(this + 0x4B0); func_@A1@(this + 0x4D0, this + @N1@,
// 0x80000000, 0). Roles UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@A1@(void* p, void* q, u32 c, s32 d);
extern "C" void func_@SELF@(u8* self) {
    if (*(u32*)(self + @N0@)) {
        func_@A0@(self + 0x4B0);
        func_@A1@(self + 0x4D0, self + @N1@, 0x80000000, 0);
    }
}
