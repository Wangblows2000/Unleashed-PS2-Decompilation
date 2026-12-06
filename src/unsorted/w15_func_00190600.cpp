// func_00190600 (SLUS_218.46, 236 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872FB0;
extern "C" s32 func_001FE690(void*);
extern "C" s32 Bitset128_ConstructWithBit(void*, s32);
extern "C" s32 func_001FEF90(s32, s32, s32);
extern "C" s32 func_00201EA0(s32, s32, s32, s32, s32);
extern "C" s32 func_00190600(u8* p0, s32 p1, s32 p2, s32 p3) {
    u32 lC0[4];
    u32 lB0[4];
    u32 lA0[4];
    u32 l90[4];
    u32 l80[4];
    u32 l70[4];
    s32 r0 = func_001FE690((u8*)&lC0);
    s32 r1 = Bitset128_ConstructWithBit((u8*)&lB0, 0x13);
    s32 r2 = func_001FEF90(D_00872FB0, r0, r1);
    s32 r3 = func_001FE690((u8*)&lA0);
    s32 r4 = Bitset128_ConstructWithBit((u8*)&l90, 0x1B);
    s32 r5 = func_001FEF90(r2, r3, r4);
    s32 r6 = func_001FE690((u8*)&l80);
    s32 r7 = Bitset128_ConstructWithBit((u8*)&l70, 0x1C);
    s32 r8 = func_001FEF90(r5, r6, r7);
    s32 r9 = func_00201EA0(*(u32*)(p0 + 0x478), p1, p2, p3, r8);
    return r9;
}
