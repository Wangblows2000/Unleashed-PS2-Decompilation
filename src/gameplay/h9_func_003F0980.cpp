#include "common.h"
extern void* D_00872F48;
extern void* D_00872CE8;
extern "C" void* func_001ED970(void* a);
extern "C" void func_003A8D80(void* a, s32 b);
extern "C" void func_003249B0(s32 a);
extern "C" void func_003F0BC0(s32 a, s32 b);
extern "C" void func_003F0980(u8* self) {
    void* r = func_001ED970(D_00872F48);
    func_003A8D80(r, 0);
    *(u8*)((u8*)D_00872CE8 + 0x6C) = 0;
    func_003249B0(3);
    func_003F0BC0(self[0x172], self[0x173]);
    *(u16*)(self + 0x4) = (u16)(*(u16*)(self + 0x4) | 1);
}
