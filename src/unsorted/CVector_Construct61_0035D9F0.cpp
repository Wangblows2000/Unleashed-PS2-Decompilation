// CVector_Construct61 (SLUS_218.46, 160 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F94C0(void*);
extern "C" s32 func_001FE690(void*);
extern "C" s32 Bitset128_ConstructWithBit(void*, s32);
extern "C" s32 func_001FEE70(s32, s32);
extern "C" void func_0035E430(void*);
extern "C" u8* CVector_Construct61(u8* p0) {
    u32 l40[4];
    u32 l30[4];
    *(void**)(p0 + 0x3C) = D_0084A2C0;
    func_001F94C0(p0 + 0x30);
    *(u32*)p0 = 0;
    *(u32*)(p0 + 0x4) = 0;
    *(u32*)(p0 + 0x8) = 0x40000000;
    *(u32*)(p0 + 0xC) = 0;
    *(u32*)(p0 + 0x10) = 0x40000000;
    *(u32*)(p0 + 0x14) = 0;
    *(u32*)(p0 + 0x18) = 0x4000;
    s32 r1 = func_001FE690((u8*)&l40);
    s32 r2 = Bitset128_ConstructWithBit((u8*)&l30, 0x23);
    s32 r3 = func_001FEE70(r1, r2);
    *(u32*)(p0 + 0x1C) = r3;
    *(u32*)(p0 + 0x20) = 0;
    *(u32*)(p0 + 0x24) = 0;
    *(u32*)(p0 + 0x28) = 0;
    func_0035E430(p0);
    return p0;
}
/* CVector_Construct61 was func_0035D9F0 (address 0x0035D9F0); evidence: analysis/naming/names.csv */
