// Family template: s = func_@A0@(); self->b(+N0) = 1; func_@A1@(tmp, s); func_@A2@(s, tmp); tmp+0xC = vptr. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A3@[];
extern "C" void* func_@A0@(void);
extern "C" void func_@A1@(u8* t, void* s);
extern "C" void func_@A2@(void* s, u8* t);
extern "C" void func_@SELF@(u8* self) {
    u8 t[16];
    void* s = func_@A0@();
    *(self + @N0@) = 1;
    func_@A1@(t, s);
    func_@A2@(s, t);
    *(volatile u32*)(t + 0xC) = (u32)D_@A3@;
}
