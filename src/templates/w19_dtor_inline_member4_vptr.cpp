// Family template: if (a) { if (a+4) { *(u32*)(a+4) = &D; func(a+4, 0); } } (inline destructor of a member at +4). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A1@(void* p, int n);
extern u8 D_@A0@[];
extern "C" void func_@SELF@(void* unused, u8* a) {
    if (a) {
        u8* p = a + 4;
        if (p) {
            *(u32*)(a + 4) = (u32)D_@A0@;
            func_@A1@(p, 0);
        }
    }
}
