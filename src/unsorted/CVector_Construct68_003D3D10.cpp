// CVector_Construct68 (SLUS_218.46, 152 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void CVector_Construct2();
extern "C" void CVector_Destruct();
extern "C" u8 D_0084A2C0[];
extern "C" void __construct_array(void*, void*, void*, s32, s32);
extern "C" void func_001F94C0(void*);
extern "C" u8* CVector_Construct68(u8* p0) {
    __construct_array(p0, (u8*)CVector_Construct2, (u8*)CVector_Destruct, 0x10, 0x10);
    *(void**)(p0 + 0x16C) = D_0084A2C0;
    func_001F94C0(p0 + 0x160);
    *(void**)(p0 + 0x17C) = D_0084A2C0;
    func_001F94C0(p0 + 0x170);
    *(u8*)(p0 + 0x1C9) = 0;
    *(u8*)(p0 + 0x1C8) = 0;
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
/* CVector_Construct68 was func_003D3D10 (address 0x003D3D10); evidence: analysis/naming/names.csv */
