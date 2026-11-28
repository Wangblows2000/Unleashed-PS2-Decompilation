// Family template: if (this->unkN0) { func_@A0@(this+N1); func_@A1@(this+N2, this->unkN3, 0x80000000, 0, 1); }
// SYMBOL: func_@SELF@
#include "common.h"
struct W22S_@SELF@ { u8 unk0[@N0@]; u32 unkN; };
extern "C" void func_@A0@(void* p);
extern "C" void func_@A1@(void* p, u32 a, u32 b, u32 c, u32 d);
extern "C" void func_@SELF@(u8* self) {
    if (*(u32*)(self + @N0@)) {
        func_@A0@(self + @N1@);
        func_@A1@(self + @N2@, *(u32*)(self + @N3@), 0x80000000, 0, 1);
    }
}
