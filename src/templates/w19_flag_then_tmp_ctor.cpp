// Family template: *(u8*)(self+@N0@) = 1; func_@A0@(t, self + @N1@, b); vptr(t+0xC) = D_@A1@. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A1@[];
extern "C" void func_@A0@(u8* t, u8* a, s32 b);
extern "C" void func_@SELF@(u8* self, s32 b) {
    u8 t[16];
    *(u8*)(self + @N0@) = 1;
    func_@A0@(t, self + @N1@, b);
    *(u32*)(t + 0xC) = (u32)D_@A1@;
}
