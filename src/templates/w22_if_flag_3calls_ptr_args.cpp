// Family template: if (this->unkN0) { func_@A0@(this->unkN1, 1, this); func_@A1@(this->unkN1, a, b, this); func_@A2@(this->unkN1, this+N2, this); }
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, s32 a, void* t);
extern "C" void func_@A1@(void* p, s32 a, s32 b, void* t);
extern "C" void func_@A2@(void* p, void* q, void* t);
extern "C" void func_@SELF@(u8* self, s32 a, s32 b) {
    if (*(u32*)(self + @N0@)) {
        func_@A0@(*(void**)(self + @N1@), 1, self);
        func_@A1@(*(void**)(self + @N1@), a, b, self);
        func_@A2@(*(void**)(self + @N1@), self + @N2@, self);
    }
}
