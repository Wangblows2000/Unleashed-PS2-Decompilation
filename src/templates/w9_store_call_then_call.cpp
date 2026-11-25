// Family template: this->unk@N0@ = func_@A0@(this); func_@A1@(this).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32 func_@A0@(void* self);
extern "C" void func_@A1@(void* self);
extern "C" void func_@SELF@(u8* self) {
    *(u32*)(self + @N0@) = func_@A0@(self);
    func_@A1@(self);
}
