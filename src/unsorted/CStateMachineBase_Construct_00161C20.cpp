// CStateMachineBase_Construct (SLUS_218.46, 136 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084B418[];
extern "C" u8 D_0084B3F0[];
extern "C" void func_001661A0(void*, void*, void*);
extern "C" void func_001660D0(void*);
extern "C" void func_00166340(void*, void*, void*);
extern "C" u8* CStateMachineBase_Construct(u8* p0) {
    u32 l2C;
    u32 l28;
    u32 l24;
    u32 l20;
    *(void**)p0 = D_0084B418;
    *(void**)p0 = D_0084B3F0;
    func_001661A0(p0 + 0x4, (u8*)&l2C, (u8*)&l28);
    func_001660D0(p0 + 0x14);
    func_00166340(p0 + 0x20, (u8*)&l24, (u8*)&l20);
    *(u32*)(p0 + 0x30) = 0;
    *(u32*)(p0 + 0x34) = 0;
    *(u32*)(p0 + 0x38) = 0;
    *(u32*)(p0 + 0x3C) = 0;
    *(u32*)(p0 + 0x40) = 0;
    func_001660D0(p0 + 0x44);
    *(u32*)(p0 + 0x50) = 0;
    *(u32*)(p0 + 0x54) = 0;
    return p0;
}
/* CStateMachineBase_Construct was func_00161C20 (address 0x00161C20); evidence: analysis/naming/names.csv */
