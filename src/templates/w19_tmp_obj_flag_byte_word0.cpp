// Family template: u8 tmp[16]; func_@A0@(tmp, self + @N0@, b); vptr(tmp+0xC) = D_@A1@; *(u8*)(self+@N1@) = 1; *(s32*)(self+@N2@) = 0. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A1@[];
extern "C" void func_@A0@(u8* tmp, u8* a, s32 b);
extern "C" void func_@SELF@(u8* self, s32 b) {
    u8 tmp[16];
    func_@A0@(tmp, self + @N0@, b);
    *(u32*)(tmp + 0xC) = (u32)D_@A1@;
    *(u8*)(self + @N1@) = 1;
    *(s32*)(self + @N2@) = 0;
}
