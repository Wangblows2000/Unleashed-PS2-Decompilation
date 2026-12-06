// CVector_Construct6 (SLUS_218.46, 92 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_007C2DD0[];
extern "C" void func_001F9760(void*, void*);
extern "C" u8* CVector_Construct6(u8* p0) {
    *(u8*)p0 = 0;
    *(void**)(p0 + 0x1C) = D_0084A2C0;
    *(u32*)(p0 + 0x10) = 0;
    *(u32*)(p0 + 0x14) = 0x3F800000;
    *(u32*)(p0 + 0x18) = 0;
    *(void**)(p0 + 0x2C) = D_0084A2C0;
    func_001F9760(p0 + 0x20, D_007C2DD0);
    *(u32*)(p0 + 0x30) = 0;
    return p0;
}
/* CVector_Construct6 was func_0017E600 (address 0x0017E600); evidence: analysis/naming/names.csv */
