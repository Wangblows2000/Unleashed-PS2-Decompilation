// Family template: if (this->unkN0) { f0(this+N1); f1(this+N2); f2(this+N3); f3(this+N4, this->unkN5, this->unkN6, 0x80000000, 0, 1); f1b(this+N2); }
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@A1@(void* p);
extern "C" void func_@A2@(void* p);
extern "C" void func_@A3@(void* p, u32 a, u32 b, u32 c, u32 d, u32 e);
extern "C" void func_@A4@(void* p);
extern "C" void func_@SELF@(u8* self) {
    if (*(u32*)(self + @N0@)) {
        func_@A0@(self + @N1@);
        func_@A1@(self + @N2@);
        func_@A2@(self + @N3@);
        func_@A3@(self + @N4@, *(u32*)(self + @N5@), *(u32*)(self + @N6@), 0x80000000, 0, 1);
        func_@A4@(self + @N2@);
    }
}
