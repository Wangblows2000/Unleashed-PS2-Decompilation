// CSonicPathCamera_Construct (SLUS_218.46, 232 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084AC40[];
extern "C" u8 D_0084AC70[];
extern "C" u8 D_00853F10[];
extern "C" u8 D_0084A2C0[];
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" void func_001F94C0(void*);
extern "C" u8* CSonicPathCamera_Construct(u8* p0) {
    CStateMachineBase_CStateBase_Construct(p0);
    *(void**)p0 = D_0084AC40;
    *(void**)p0 = D_0084AC70;
    *(void**)p0 = D_00853F10;
    *(u8*)(p0 + 0x5C) = 0;
    *(u32*)(p0 + 0x60) = -1;
    *(u32*)(p0 + 0x64) = 0;
    *(u32*)(p0 + 0x68) = 0;
    *(u32*)(p0 + 0x80) = 0;
    *(u32*)(p0 + 0x84) = 0;
    *(u32*)(p0 + 0x88) = 0;
    *(u32*)(p0 + 0x8C) = 0;
    *(void**)(p0 + 0x9C) = D_0084A2C0;
    func_001F94C0(p0 + 0x90);
    *(void**)(p0 + 0xAC) = D_0084A2C0;
    func_001F94C0(p0 + 0xA0);
    *(void**)(p0 + 0xBC) = D_0084A2C0;
    func_001F94C0(p0 + 0xB0);
    *(void**)(p0 + 0xDC) = D_0084A2C0;
    func_001F94C0(p0 + 0xD0);
    *(void**)(p0 + 0xFC) = D_0084A2C0;
    func_001F94C0(p0 + 0xF0);
    *(void**)(p0 + 0x10C) = D_0084A2C0;
    func_001F94C0(p0 + 0x100);
    return p0;
}
/* CSonicPathCamera_Construct was func_003008D0 (address 0x003008D0); evidence: analysis/naming/names.csv */
