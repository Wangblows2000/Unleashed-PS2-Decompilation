// Family template: two sequential temporaries t=f(self+N0,a), vptr store, t=f(self+N1,b), vptr store (inline dtors). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A1@[];
extern "C" void func_@A0@(u8* tmp, u8* a, s32 b);
extern "C" void func_@SELF@(u8* self, s32 a, s32 b) {
    u8 t1[16];
    u8 t2[16];
    func_@A0@(t1, self + @N0@, a);
    *(volatile u32*)(t1 + 0xC) = (u32)D_@A1@;
    func_@A0@(t2, self + @N1@, b);
    *(volatile u32*)(t2 + 0xC) = (u32)D_@A1@;
}
