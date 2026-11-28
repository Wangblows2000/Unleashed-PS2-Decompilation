// Family template: u8 tmp[16]; func_@A0@(tmp, b, self + @N0@); vptr(tmp+0xC) = D_@A1@. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A1@[];
extern "C" void func_@A0@(u8* tmp, s32 b, u8* a);
extern "C" void func_@SELF@(u8* self, s32 b) {
    u8 tmp[16];
    func_@A0@(tmp, b, self + @N0@);
    *(u32*)(tmp + 0xC) = (u32)D_@A1@;
}
