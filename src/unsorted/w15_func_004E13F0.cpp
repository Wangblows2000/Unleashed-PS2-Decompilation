// CVector_Construct91 (SLUS_218.46, 140 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084AC40[];
extern "C" u8 D_0084AC70[];
extern "C" u8 D_0085CF70[];
extern "C" u8 D_0084A2C0[];
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" void func_001F94C0(void*);
extern "C" u8* CVector_Construct91(u8* p0) {
    CStateMachineBase_CStateBase_Construct(p0);
    *(void**)p0 = D_0084AC40;
    *(void**)p0 = D_0084AC70;
    *(void**)p0 = D_0085CF70;
    *(u32*)(p0 + 0x5C) = 0;
    *(void**)(p0 + 0x6C) = D_0084A2C0;
    func_001F94C0(p0 + 0x60);
    *(void**)(p0 + 0x7C) = D_0084A2C0;
    func_001F94C0(p0 + 0x70);
    *(void**)(p0 + 0x8C) = D_0084A2C0;
    func_001F94C0(p0 + 0x80);
    return p0;
}
/* CVector_Construct91 was func_004E13F0 (address 0x004E13F0); evidence: analysis/naming/names.csv */
