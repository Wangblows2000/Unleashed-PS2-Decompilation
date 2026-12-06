// CVector_Construct47 (SLUS_218.46, 120 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_007C2DD0[];
extern "C" void func_001F9760(void*, void*);
extern "C" void func_002EA260(void*);
extern "C" u8* CVector_Construct47(u8* p0, s32 p1) {
    *(void**)(p0 + 0xC) = D_0084A2C0;
    func_001F9760(p0, D_007C2DD0);
    *(void**)(p0 + 0x1C) = D_0084A2C0;
    func_001F9760(p0 + 0x10, D_007C2DD0);
    *(u32*)(p0 + 0x20) = 0;
    *(u32*)(p0 + 0x24) = 0;
    *(u32*)(p0 + 0x28) = p1;
    func_002EA260(p0 + 0x2C);
    return p0;
}
/* CVector_Construct47 was func_002E9330 (address 0x002E9330); evidence: analysis/naming/names.csv */
