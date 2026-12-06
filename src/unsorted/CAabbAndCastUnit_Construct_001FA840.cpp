// CAabbAndCastUnit_Construct (SLUS_218.46, 112 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084F4F0[];
extern "C" void func_00201B20(void*);
extern "C" void func_001FA8B0(void*, s32, s32);
extern "C" u8* CAabbAndCastUnit_Construct(u8* p0, s32 p1, s32 p2, s32 p3) {
    func_00201B20(p0);
    *(void**)p0 = D_0084F4F0;
    *(u32*)(p0 + 0x20) = 0;
    *(u32*)(p0 + 0x24) = 0;
    *(u32*)(p0 + 0x2C) = 0;
    *(u32*)(p0 + 0x30) = 0;
    *(u32*)(p0 + 0x34) = 0;
    func_001FA8B0(p0, p2, p3);
    return p0;
}
/* CAabbAndCastUnit_Construct was func_001FA840 (address 0x001FA840); evidence: analysis/naming/names.csv */
