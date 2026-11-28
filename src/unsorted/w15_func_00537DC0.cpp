// func_00537DC0 (SLUS_218.46, 92 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00537DC0(u8* p0, s32 p1, s32 p2, s32 p3) {
    u16 t0 = *(u16*)(p0 + 0x4);
    u8* t1 = *(u8**)((p0 + ((s32)t0 << 6)) + 0x24);
    *(u16*)(t1 + 0x2) = 0x3000;
    *(u16*)t1 = p3;
    *(u32*)(t1 + 0x4) = p2;
    *(u32*)(t1 + 0x8) = 0x11000000;
    *(u32*)(t1 + 0xC) = ((p1 | ((s32)p3 << 16)) | 0x6C000000);
    *(u32*)((p0 + ((s32)t0 << 6)) + 0x48) = 0;
    u32 t8 = *(u32*)((p0 + ((s32)t0 << 6)) + 0x24);
    *(u32*)((p0 + ((s32)t0 << 6)) + 0x24) = (t8 + 16);
    u32 t10 = *(u32*)((p0 + ((s32)t0 << 6)) + 0x3C);
    *(u32*)((p0 + ((s32)t0 << 6)) + 0x3C) = (t10 + 1);
}
