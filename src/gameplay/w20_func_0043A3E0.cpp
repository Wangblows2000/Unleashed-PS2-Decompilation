#include "common.h"
// -O0. Constructor-like initialiser (TENTATIVE): as func_0043C630 plus word fields at +0/+4/+8 and a temporary
// built by func_000DB420 whose vptr (D_0084A2C0) is stored at its +0xC; returns this.
extern "C" u8 D_0084A2C0[];
extern "C" u32 D_00815CA0[4];
extern "C" u8 D_007C2DD0[];
extern "C" void func_001F94C0(void* p);
extern "C" void func_000DB420(void* a, void* b, void* c);
extern "C" u8* func_0043A3E0(u8* self) {
    u32 tmp[4];
    *(u8**)(self + 0x1C) = D_0084A2C0;
    func_001F94C0(self + 0x10);
    *(u32*)(self + 0) = 0;
    *(u32*)(self + 4) = 0;
    *(u32*)(self + 8) = D_00815CA0[0];
    self[0xC] = 1;
    func_000DB420(tmp, self + 0x10, D_007C2DD0);
    tmp[3] = (u32)D_0084A2C0;
    return self;
}
