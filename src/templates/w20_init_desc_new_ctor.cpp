// SYMBOL: func_@SELF@
#include "common.h"
// Build a 0x3C-byte descriptor on the stack, then new(0x280) and construct it with the descriptor.
extern "C" void* __nw__FUi(u32);
extern "C" void func_@A0@(void*, u32, u32, void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void* func_@SELF@(void* unused) {
    u8 L[0x3C];
    func_@A0@(L, 0x3C, 0x1003000B, unused);
    *(u32*)(L + 0x34) = 0xBF800000;
    *(u32*)(L + 0x2C) = 0;
    *(u32*)(L + 0x30) = 0;
    *(u32*)(L + 0x38) = 0;
    void* o = __nw__FUi(0x280);
    if (o) o = func_@A1@(o, L);
    return o;
}
