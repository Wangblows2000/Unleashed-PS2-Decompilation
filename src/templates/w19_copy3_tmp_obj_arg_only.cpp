// Family template: copy three words self+@N0@/@N1@/@N2@ to self+@N3@/@N4@/@N5@; u8 tmp[16]; func_@A0@(tmp, self + @N6@, self + @N7@); vptr(tmp+0xC) = D_@A1@. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A1@[];
extern "C" void func_@A0@(u8* tmp, u8* a, u8* b);
extern "C" void func_@SELF@(u8* self) {
    u8 tmp[16];
    *(s32*)(self + @N3@) = *(s32*)(self + @N0@);
    *(s32*)(self + @N4@) = *(s32*)(self + @N1@);
    *(s32*)(self + @N5@) = *(s32*)(self + @N2@);
    func_@A0@(tmp, self + @N6@, self + @N7@);
    *(u32*)(tmp + 0xC) = (u32)D_@A1@;
}
