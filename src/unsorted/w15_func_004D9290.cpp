// CVector_Construct89 (SLUS_218.46, 180 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084B4B0[];
extern "C" u8 D_0085CBE0[];
extern "C" u8 D_0084A2C0[];
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" void func_001F94C0(void*);
extern "C" u8* CVector_Construct89(u8* p0) {
    CStateMachineBase_CStateBase_Construct(p0);
    *(void**)p0 = D_0084B4B0;
    *(void**)p0 = D_0085CBE0;
    *(void**)(p0 + 0x6C) = D_0084A2C0;
    func_001F94C0(p0 + 0x60);
    *(u32*)(p0 + 0x70) = -1;
    *(void**)(p0 + 0x8C) = D_0084A2C0;
    func_001F94C0(p0 + 0x80);
    *(void**)(p0 + 0x9C) = D_0084A2C0;
    func_001F94C0(p0 + 0x90);
    *(void**)(p0 + 0xAC) = D_0084A2C0;
    func_001F94C0(p0 + 0xA0);
    *(u32*)(p0 + 0xB4) = 0;
    *(u32*)(p0 + 0xB8) = 0;
    *(void**)(p0 + 0xCC) = D_0084A2C0;
    func_001F94C0(p0 + 0xC0);
    return p0;
}
/* CVector_Construct89 was func_004D9290 (address 0x004D9290); evidence: analysis/naming/names.csv */
