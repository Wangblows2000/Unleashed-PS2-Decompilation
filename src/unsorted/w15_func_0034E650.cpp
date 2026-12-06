// CVector_Construct57 (SLUS_218.46, 132 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084B4B0[];
extern "C" u8 D_0084B470[];
extern "C" u8 D_0084BC80[];
extern "C" u8 D_00854970[];
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_007C2DD0[];
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" void func_001F9760(void*, void*);
extern "C" u8* CVector_Construct57(u8* p0) {
    CStateMachineBase_CStateBase_Construct(p0);
    *(void**)p0 = D_0084B4B0;
    *(void**)p0 = D_0084B470;
    *(void**)p0 = D_0084BC80;
    *(u32*)(p0 + 0x5C) = 0;
    *(void**)p0 = D_00854970;
    *(u32*)(p0 + 0x60) = -1;
    *(void**)(p0 + 0x7C) = D_0084A2C0;
    func_001F9760(p0 + 0x70, D_007C2DD0);
    *(u32*)(p0 + 0x80) = 0;
    return p0;
}
/* CVector_Construct57 was func_0034E650 (address 0x0034E650); evidence: analysis/naming/names.csv */
