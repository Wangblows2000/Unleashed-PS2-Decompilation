// CSonicBossBatteryController_Construct (SLUS_218.46, 112 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0085AB10[];
extern "C" void func_002A34D0(void*);
extern "C" void func_0067ECC8(void*, s32, s32);
extern "C" u8* CSonicBossBatteryController_Construct(u8* p0, s32 p1) {
    func_002A34D0(p0);
    *(void**)(p0 + 0x8) = D_0085AB10;
    *(u32*)(p0 + 0xC) = 0;
    *(u32*)(p0 + 0x10) = 0;
    *(u32*)(p0 + 0x28) = 0;
    *(u32*)(p0 + 0x2C) = p1;
    *(u32*)(p0 + 0x30) = -1;
    *(u32*)(p0 + 0x34) = -1;
    *(u32*)(p0 + 0x3C) = 0;
    func_0067ECC8(p0 + 0x14, 0, 0x14);
    return p0;
}
/* CSonicBossBatteryController_Construct was func_0048CE70 (address 0x0048CE70); evidence: analysis/naming/names.csv */
