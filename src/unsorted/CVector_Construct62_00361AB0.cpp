// CVector_Construct62 (SLUS_218.46, 176 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084AC40[];
extern "C" u8 D_0084AC70[];
extern "C" u8 D_00854E80[];
extern "C" u8 D_0084A2C0[];
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" void func_001F94C0(void*);
extern "C" u8* CVector_Construct62(u8* p0) {
    CStateMachineBase_CStateBase_Construct(p0);
    *(void**)p0 = D_0084AC40;
    *(void**)p0 = D_0084AC70;
    *(void**)p0 = D_00854E80;
    *(u32*)(p0 + 0x5C) = -1;
    *(u32*)(p0 + 0x60) = 0;
    *(u32*)(p0 + 0x64) = 0x40A00000;
    *(u32*)(p0 + 0x68) = 0;
    *(u32*)(p0 + 0x6C) = 0x3F800000;
    *(u32*)(p0 + 0x70) = 0;
    *(u32*)(p0 + 0x74) = 0;
    *(void**)(p0 + 0x8C) = D_0084A2C0;
    func_001F94C0(p0 + 0x80);
    *(void**)(p0 + 0x9C) = D_0084A2C0;
    func_001F94C0(p0 + 0x90);
    *(void**)(p0 + 0xBC) = D_0084A2C0;
    func_001F94C0(p0 + 0xB0);
    return p0;
}
/* CVector_Construct62 was func_00361AB0 (address 0x00361AB0); evidence: analysis/naming/names.csv */
