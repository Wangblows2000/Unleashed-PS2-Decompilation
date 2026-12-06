// CPhantomUnit_Construct3 (SLUS_218.46, 128 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084F520[];
extern "C" void func_00201B20(void*);
extern "C" void CPhantomUnit_LoadPackfile(void*, s32, s32, s32);
extern "C" u8* CPhantomUnit_Construct3(u8* p0, s32 p1, s32 p2, s32 p3, s32 p4) {
    func_00201B20(p0);
    *(void**)p0 = D_0084F520;
    *(u32*)(p0 + 0x20) = 0;
    *(u32*)(p0 + 0x28) = 0;
    *(u32*)(p0 + 0x2C) = 1;
    *(u32*)(p0 + 0x34) = 0;
    CPhantomUnit_LoadPackfile(p0, p2, p3, p4);
    return p0;
}
/* CPhantomUnit_Construct3 was func_001FB510 (address 0x001FB510); evidence: analysis/naming/names.csv */
