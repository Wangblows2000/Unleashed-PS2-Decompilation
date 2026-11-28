#include "common.h"
// -O0. Constructor-like initialiser (TENTATIVE): vptr D_0084A2C0 at +0x1C, sub-object at +0x10 initialised by
// func_001F94C0, byte at +0 cleared, byte at +0x48 set to 1; returns this.
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F94C0(void* p);
extern "C" u8* func_0043C630(u8* self) {
    *(u8**)(self + 0x1C) = D_0084A2C0;
    func_001F94C0(self + 0x10);
    self[0] = 0;
    self[0x48] = 1;
    return self;
}
