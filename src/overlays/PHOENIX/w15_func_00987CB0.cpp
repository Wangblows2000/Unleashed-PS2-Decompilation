// func_00987CB0 (PS2ROOT/BIN/PHOENIX.BIN, 164 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872F48;
extern "C" s32 func_001ECFA0(s32);
extern "C" void func_00201E80(void*, s32);
extern "C" s32 func_001FE690(void*);
extern "C" s32 Bitset128_ConstructWithBit(void*, s32);
extern "C" s32 func_001FEE70(s32, s32);
extern "C" s32 func_00201E90(void*, s32, s32, s32, s32, s32);
extern "C" s32 func_00987CB0(s32 p0, s32 p1, s32 p2, s32 p3, s32 p4) {
    u32 l8C;
    u32 l70[7];
    u32 l60[4];
    s32 r0 = func_001ECFA0(D_00872F48);
    func_00201E80((u8*)&l8C, r0);
    s32 r2 = func_001FE690((u8*)&l70);
    s32 r3 = Bitset128_ConstructWithBit((u8*)&l60, 0xB);
    s32 r4 = func_001FEE70(r2, r3);
    s32 r5 = func_00201E90((u8*)&l8C, p3, p4, p1, p2, r4);
    return (r5 & 0xFF);
}
