// Family template: if the word at +@N0@ is set: func_@A0@(this + @N1@); func_@A1@(this + 0x4B0);
// func_@A2@(this + 0x4D0, word at +@N2@, word at +@N3@, 0x80000000, 0, 1). Roles UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@A1@(void* p);
extern "C" void func_@A2@(void* p, u32 a, u32 b, u32 c, s32 d, s32 e);
extern "C" void func_@SELF@(u8* self) {
    if (*(u32*)(self + @N0@)) {
        func_@A0@(self + @N1@);
        func_@A1@(self + 0x4B0);
        func_@A2@(self + 0x4D0, *(u32*)(self + @N2@), *(u32*)(self + @N3@), 0x80000000, 0, 1);
    }
}
