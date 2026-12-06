// func_002F95B0 (SLUS_218.46, 120 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void CVector_Destruct57();
extern "C" void __construct_array(void*, void*, void*, s32, s32);
extern "C" void CVector_Construct52(void*);
extern "C" u8* func_002F95B0(u8* p0) {
    __construct_array(p0 + 0x30, (u8*)CVector_Construct52, (u8*)CVector_Destruct57, 0x20, 0x10);
    CVector_Construct52(p0 + 0x230);
    *(u32*)p0 = 2;
    *(u32*)(p0 + 0x4) = 0x40000000;
    *(u32*)(p0 + 0x8) = 0x40400000;
    *(u32*)(p0 + 0xC) = 0;
    *(u32*)(p0 + 0x10) = 0;
    *(u32*)(p0 + 0x14) = 0;
    *(u32*)(p0 + 0x1C) = 0;
    *(u32*)(p0 + 0x20) = 0;
    return p0;
}
