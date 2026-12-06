// CPlayer3DNormalCamera3_Construct (SLUS_218.46, 308 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084AC40[];
extern "C" u8 D_0084AC70[];
extern "C" u8 D_00852AD0[];
extern "C" u8 D_0084A2C0[];
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" void func_001F94C0(void*);
extern "C" u8* CPlayer3DNormalCamera3_Construct(u8* p0) {
    CStateMachineBase_CStateBase_Construct(p0);
    *(void**)p0 = D_0084AC40;
    *(void**)p0 = D_0084AC70;
    *(void**)p0 = D_00852AD0;
    *(u8*)(p0 + 0x5C) = 0;
    *(u32*)(p0 + 0x60) = 0;
    *(u32*)(p0 + 0x64) = 0;
    *(u32*)(p0 + 0x68) = 0;
    *(u32*)(p0 + 0x6C) = 0;
    *(u32*)(p0 + 0x70) = 0;
    *(u32*)(p0 + 0x74) = 0;
    *(void**)(p0 + 0x8C) = D_0084A2C0;
    func_001F94C0(p0 + 0x80);
    *(void**)(p0 + 0x9C) = D_0084A2C0;
    func_001F94C0(p0 + 0x90);
    *(void**)(p0 + 0xAC) = D_0084A2C0;
    func_001F94C0(p0 + 0xA0);
    *(void**)(p0 + 0xCC) = D_0084A2C0;
    func_001F94C0(p0 + 0xC0);
    *(u32*)(p0 + 0xD4) = 0;
    *(void**)(p0 + 0xEC) = D_0084A2C0;
    func_001F94C0(p0 + 0xE0);
    *(void**)(p0 + 0xFC) = D_0084A2C0;
    func_001F94C0(p0 + 0xF0);
    *(void**)(p0 + 0x10C) = D_0084A2C0;
    func_001F94C0(p0 + 0x100);
    *(void**)(p0 + 0x11C) = D_0084A2C0;
    func_001F94C0(p0 + 0x110);
    *(void**)(p0 + 0x12C) = D_0084A2C0;
    func_001F94C0(p0 + 0x120);
    *(void**)(p0 + 0x14C) = D_0084A2C0;
    func_001F94C0(p0 + 0x140);
    return p0;
}
/* CPlayer3DNormalCamera3_Construct was func_002B2DC0 (address 0x002B2DC0); evidence: analysis/naming/names.csv */
