// CVector_Construct41 (SLUS_218.46, 96 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F94C0(void*);
extern "C" void CVector_Construct33(void*);
extern "C" void CVector_Construct34(void*);
extern "C" u8* CVector_Construct41(u8* p0) {
    *(void**)(p0 + 0x1C) = D_0084A2C0;
    func_001F94C0(p0 + 0x10);
    *(void**)(p0 + 0x2C) = D_0084A2C0;
    func_001F94C0(p0 + 0x20);
    CVector_Construct33(p0 + 0x30);
    CVector_Construct34(p0 + 0x70);
    *(u32*)p0 = 0;
    return p0;
}
/* CVector_Construct41 was func_002AEFC0 (address 0x002AEFC0); evidence: analysis/naming/names.csv */
