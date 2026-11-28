// Family template: t = func_@A1@(func_@A0@(self->D0(N0)), b) into a 16-byte stack tmp; func_@A2@(self->D0, t); tmp+0xC = vptr. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A3@[];
extern "C" s32 func_@A0@(void* d);
extern "C" void func_@A1@(u8* t, s32 a, s32 b);
extern "C" void func_@A2@(void* d, u8* t);
extern "C" void func_@SELF@(u8* self, s32 b) {
    u8 t[16];
    func_@A1@(t, func_@A0@(*(void**)(self + @N0@)), b);
    func_@A2@(*(void**)(self + @N0@), t);
    *(volatile u32*)(t + 0xC) = (u32)D_@A3@;
}
