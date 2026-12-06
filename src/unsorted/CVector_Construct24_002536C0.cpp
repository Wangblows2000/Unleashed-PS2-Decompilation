// CVector_Construct24 (SLUS_218.46, 100 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void CVector_Construct2();
extern "C" void CVector_Destruct();
extern "C" u8 D_0084A2C0[];
extern "C" void __construct_array(void*, void*, void*, s32, s32);
extern "C" void func_001F94C0(void*);
extern "C" u8* CVector_Construct24(u8* p0) {
    __construct_array(p0 + 0x10, (u8*)CVector_Construct2, (u8*)CVector_Destruct, 0x10, 0x10);
    *(void**)(p0 + 0x11C) = D_0084A2C0;
    func_001F94C0(p0 + 0x110);
    *(u32*)p0 = 0x10;
    *(u32*)(p0 + 0x4) = 0;
    return p0;
}
/* CVector_Construct24 was func_002536C0 (address 0x002536C0); evidence: analysis/naming/names.csv */
