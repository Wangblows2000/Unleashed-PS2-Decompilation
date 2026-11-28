// Family template: o = func_@A0@(); func_@A1@(t1, o); func_@A2@(t2, *(s32*)(b+0x10), t1); set vptr(t1+0xC), vptr(t2+0xC) = D_@A3@. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A3@[];
extern "C" void* func_@A0@(void);
extern "C" void func_@A1@(u8* t, void* o);
extern "C" void func_@A2@(u8* t, s32 a, u8* c);
extern "C" void func_@SELF@(void* self, u8* b) {
    u8 t1[16];
    u8 t2[16];
    func_@A1@(t1, func_@A0@());
    func_@A2@(t2, *(s32*)(b + 0x10), t1);
    *(u32*)(t2 + 0xC) = (u32)D_@A3@;
    *(u32*)(t1 + 0xC) = (u32)D_@A3@;
}
