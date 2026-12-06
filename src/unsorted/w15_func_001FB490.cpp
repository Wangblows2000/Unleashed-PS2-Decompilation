// CPhantomUnit_Construct2 (SLUS_218.46, 120 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084F520[];
extern "C" void func_00201B20(void*);
extern "C" void func_001FB590(void*, s32, s32);
extern "C" u8* CPhantomUnit_Construct2(u8* p0, s32 p1, s32 p2, s32 p3) {
    func_00201B20(p0);
    *(void**)p0 = D_0084F520;
    *(u32*)(p0 + 0x20) = 0;
    *(u32*)(p0 + 0x30) = 0;
    *(u32*)(p0 + 0x38) = 0;
    *(u32*)(p0 + 0x28) = 0;
    *(u32*)(p0 + 0x2C) = 1;
    *(u32*)(p0 + 0x34) = 0;
    func_001FB590(p0, p2, p3);
    return p0;
}
/* CPhantomUnit_Construct2 was func_001FB490 (address 0x001FB490); evidence: analysis/naming/names.csv */
