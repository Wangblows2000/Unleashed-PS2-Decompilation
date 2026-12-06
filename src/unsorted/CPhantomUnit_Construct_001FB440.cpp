// CPhantomUnit_Construct (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084F520[];
extern "C" void func_00201B20(void*);
extern "C" u8* CPhantomUnit_Construct(u8* p0) {
    func_00201B20(p0);
    *(void**)p0 = D_0084F520;
    *(u32*)(p0 + 0x20) = 0;
    *(u32*)(p0 + 0x30) = 0;
    *(u32*)(p0 + 0x38) = 0;
    *(u32*)(p0 + 0x28) = 0;
    *(u32*)(p0 + 0x2C) = 1;
    return p0;
}
/* CPhantomUnit_Construct was func_001FB440 (address 0x001FB440); evidence: analysis/naming/names.csv */
