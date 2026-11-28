// Family template: *(u32*)self = (u32)D_@A1@ (vtable); func_@A0@(self + 4); return self. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A1@[];
extern "C" void func_@A0@(void* p);
extern "C" void* func_@SELF@(u8* self) {
    *(u32*)self = (u32)D_@A1@;
    func_@A0@(self + 4);
    return self;
}
