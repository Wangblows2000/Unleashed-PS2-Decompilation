#include "common.h"
extern "C" u8* func_002D6230(u8* a0);
extern "C" void func_001EF2E0(u8* t, u32 a1);
extern "C" void func_002D57E0(u8* self, u8* t);
extern "C" void func_002D5700(u8* self) {
    u8 t[64];
    u8* p = func_002D6230(*(u8**)(self + 0x20));
    u32 a1 = *(u32*)(p + 0xD0);
    func_001EF2E0(t, a1);
    func_002D57E0(self, t);
    *(u32*)(self + 0x28) = 0;
    *(u8*)(self + 0x2C) = 1;
    *(u32*)(self + 0x24) = 0;
}
