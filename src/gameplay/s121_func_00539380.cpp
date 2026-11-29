#include "common.h"
extern "C" u8 D_008A4350[];
extern "C" u8 D_008A4368[];
extern "C" u8 D_008A4388[];
extern "C" u8 D_008A4398[];
extern "C" u8 D_0076BAA0[];
extern "C" u8 D_0076BAD0[];
extern "C" u8 D_0076BAB0[];
extern "C" void func_005380D0(s32 a);
extern "C" s32 func_00539380(u8* a, s32 b) {
    if (a == 0) return -1;
    u32 idx = b & 0xFF;
    u32 off = idx * 0x160;
    u8* e = D_008A4350 + off;
    u32 t = idx << 3;
    *(u64*)(e + 0x10) = *(u64*)(a + 0x10);
    *(u64*)(D_008A4368 + off) = *(u64*)(D_0076BAA0 + t);
    *(u64*)(e + 0x30) = *(u64*)(a + 0x18);
    *(u64*)(D_008A4388 + off) = *(u64*)(D_0076BAD0 + t);
    *(u64*)(e + 0x40) = *(u64*)(a + 0x20);
    *(u64*)(D_008A4398 + off) = *(u64*)(D_0076BAB0 + t);
    func_005380D0(b);
    return 0;
}
