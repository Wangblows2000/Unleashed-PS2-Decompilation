// Family template: if (this->wN0 == 1 && this->wN1) { f0(this+N2); u8 tmp[0x40]; f1(tmp, this+N3, this+N4); f2(tmp, this+N5); f2(tmp, this+N6); f3(tmp, this+N7, this+N8, 0x80000000, 0); }
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@A1@(void* t, void* a, void* b);
extern "C" void func_@A2@(void* t, void* a);
extern "C" void func_@A3@(void* t, void* a, void* b, u32 c, u32 d);
extern "C" void func_@SELF@(u8* self) {
    if (*(s32*)(self + @N0@) == 1) {
        if (*(u32*)(self + @N1@)) {
            func_@A0@(self + @N2@);
            u8 tmp[0x40];
            func_@A1@(tmp, self + @N3@, self + @N4@);
            func_@A2@(tmp, self + @N5@);
            func_@A2@(tmp, self + @N6@);
            func_@A3@(tmp, self + @N7@, self + @N8@, 0x80000000, 0);
        }
    }
}
