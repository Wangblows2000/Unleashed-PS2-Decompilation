// Family template: func_@A0@(this); if (!arg && !this->unkN0) *(u16*)(this+N1) |= 1.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* self);
extern "C" void func_@SELF@(u8* self, s32 a) {
    func_@A0@(self);
    if (!a) {
        if (!*(u32*)(self + @N0@)) *(u16*)(self + @N1@) |= 1;
    }
}
