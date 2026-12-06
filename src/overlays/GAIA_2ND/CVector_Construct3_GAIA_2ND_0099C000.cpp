// CVector_Construct3_GAIA_2ND (PS2ROOT/BIN/GAIA_2ND.BIN, 152 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void CVector_Construct4_GAIA_2ND();
extern "C" void CVector_Destruct_GAIA_2ND();
extern "C" u8 D_0086F090[];
extern "C" void __construct_array(void*, void*, void*, s32, s32);
extern "C" void func_001F94C0(void*);
extern "C" u8* CVector_Construct3_GAIA_2ND(u8* p0) {
    __construct_array(p0, (u8*)CVector_Construct4_GAIA_2ND, (u8*)CVector_Destruct_GAIA_2ND, 0x10, 0x10);
    *(void**)(p0 + 0x16C) = D_0086F090;
    func_001F94C0(p0 + 0x160);
    *(void**)(p0 + 0x17C) = D_0086F090;
    func_001F94C0(p0 + 0x170);
    *(u32*)(p0 + 0x1CC) = 0;
    *(u32*)(p0 + 0x1C8) = 0;
    *(u32*)(p0 + 0x1C0) = 0;
    *(u32*)(p0 + 0x114) = 0;
    *(u32*)(p0 + 0x110) = 0;
    *(u32*)(p0 + 0x128) = 0x3F800000;
    *(u32*)(p0 + 0x12C) = 0;
    *(u32*)(p0 + 0x140) = 0;
    *(u32*)(p0 + 0x144) = 0x3F800000;
    *(u32*)(p0 + 0x158) = 0x3F800000;
    *(u32*)(p0 + 0x15C) = 0x3F800000;
    return p0;
}
