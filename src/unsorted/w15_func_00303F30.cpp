// func_00303F30 (SLUS_218.46, 312 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007D25A0[];
extern "C" u8 D_007D25A8[];
extern "C" u8 D_007D25B0[];
extern "C" u8 D_007D25C0[];
extern "C" u8 D_007D25C8[];
extern "C" u8 D_007D25D8[];
extern "C" u8 D_007D25E0[];
extern "C" u8 D_007D25E8[];
extern "C" u8 D_007D25F8[];
extern "C" u8 D_007D2600[];
extern "C" u8 D_007D2610[];
extern "C" void func_005BAE50(void*, void*);
extern "C" void func_00304070(void*);
extern "C" u8* func_00303F30(u8* p0) {
    u32 l2C;
    l2C = 0;
    func_005BAE50(D_007D25A0, (u8*)&l2C);
    *(u32*)p0 = l2C;
    func_005BAE50(D_007D25A8, (u8*)&l2C);
    *(u32*)(p0 + 0x4) = l2C;
    func_005BAE50(D_007D25B0, (u8*)&l2C);
    *(u32*)(p0 + 0x8) = l2C;
    func_005BAE50(D_007D25C0, (u8*)&l2C);
    *(u32*)(p0 + 0xC) = l2C;
    func_005BAE50(D_007D25C8, (u8*)&l2C);
    *(u32*)(p0 + 0x10) = l2C;
    func_005BAE50(D_007D25D8, (u8*)&l2C);
    *(u32*)(p0 + 0x14) = l2C;
    func_005BAE50(D_007D25E0, (u8*)&l2C);
    *(u32*)(p0 + 0x18) = l2C;
    func_005BAE50(D_007D25E8, (u8*)&l2C);
    *(u32*)(p0 + 0x1C) = l2C;
    func_005BAE50(D_007D25F8, (u8*)&l2C);
    *(u32*)(p0 + 0x20) = l2C;
    func_005BAE50(D_007D2600, (u8*)&l2C);
    *(u32*)(p0 + 0x24) = l2C;
    func_005BAE50(D_007D2610, (u8*)&l2C);
    *(u32*)(p0 + 0x28) = l2C;
    func_00304070(p0);
    return p0;
}
