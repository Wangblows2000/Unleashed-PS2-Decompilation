// func_00537270 (SLUS_218.46, 152 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00873F48;
extern "C" u8* func_00537960(s32, s32);
extern "C" s32 func_00537B60(s32, void*);
extern "C" s32 func_00537270() {
    u8* r0 = func_00537960(D_00873F48, 1);
    *(u32*)r0 = 0x30000000;
    *(u32*)(r0 + 0x4) = 0xAAAAAAAA;
    *(u32*)(r0 + 0x8) = 0xBBBBBBBB;
    *(u32*)(r0 + 0xC) = 0x3F800000;
    *(u32*)(r0 + 0x10) = 0x3F800000;
    *(u32*)(r0 + 0x14) = 0x31000000;
    *(u32*)(r0 + 0x18) = 0x66666666;
    *(u32*)(r0 + 0x1C) = 0x77777777;
    *(u32*)(r0 + 0x20) = 0x88888888;
    *(u32*)(r0 + 0x24) = 0x99999999;
    *(u32*)(r0 + 0x28) = 0;
    *(u32*)(r0 + 0x2C) = 0;
    s32 r1 = func_00537B60(D_00873F48, r0 + 0x30);
    return r1;
}
