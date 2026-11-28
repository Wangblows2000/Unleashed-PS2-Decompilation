// Family template: u8 tmp[16]; func_@A0@(tmp, self + @N0@, D_@A2@); vptr(tmp+0xC) = D_@A1@; *(s32*)(self+@N1@) = 0. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A1@[];
extern u8 D_@A2@[];
extern "C" void func_@A0@(u8* tmp, u8* a, u8* b);
extern "C" void func_@SELF@(u8* self) {
    u8 tmp[16];
    func_@A0@(tmp, self + @N0@, D_@A2@);
    *(u32*)(tmp + 0xC) = (u32)D_@A1@;
    *(s32*)(self + @N1@) = 0;
}
