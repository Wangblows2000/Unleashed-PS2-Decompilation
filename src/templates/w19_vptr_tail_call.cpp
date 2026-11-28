// Family template: *(u32*)(self+0xC) = (u32)D_@A1@; tail call func_@A0@(self). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A1@[];
extern "C" void func_@A0@(void* self);
extern "C" void func_@SELF@(u8* self) {
    *(u32*)(self + 0xC) = (u32)D_@A1@;
    func_@A0@(self);
}
