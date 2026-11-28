// Family template: p = this->ptrN0; if (p) { if (this->flagN1) { p->wN2 = this->wN3; func_@A0@(this->ptrN0, this->wN4, this+N5); } }
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, u32 a, void* q);
extern "C" void func_@SELF@(u8* self) {
    u8* p = *(u8**)(self + @N0@);
    if (p) {
        if (*(u32*)(self + @N1@)) {
            *(u32*)(p + @N2@) = *(u32*)(self + @N3@);
            func_@A0@(*(u8**)(self + @N0@), *(u32*)(self + @N4@), self + @N5@);
        }
    }
}
