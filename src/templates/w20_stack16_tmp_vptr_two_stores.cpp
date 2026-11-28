// Family template: 16-byte stack temp built by call from self+0x70, vtable word stored at +12, then two member stores
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void*, void*, u32);
extern u8 D_@A1@[];
extern "C" void func_@SELF@(u8* self, u32 a, u32 b, u8 c) {
    u8 L[16];
    func_@A0@(L, self + 0x70, a);
    *(u32*)(L + 12) = (u32)D_@A1@;
    *(u32*)(self + 0x80) = b;
    self[0xE1] = c;
}
