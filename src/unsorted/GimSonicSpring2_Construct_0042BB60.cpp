// GimSonicSpring2_Construct (SLUS_218.46, 112 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00859090[];
extern "C" u8 D_008590C0[];
extern "C" u8 D_007C2DC0[];
extern "C" u8 D_007C2DC4[];
extern "C" u8 D_007C2DC8[];
extern "C" u8 D_007C2DCC[];
extern "C" void GimSonicSpring_Construct(void*);
extern "C" u8* GimSonicSpring2_Construct(u8* p0) {
    GimSonicSpring_Construct(p0);
    *(void**)(p0 + 0x1C) = D_00859090;
    *(void**)(p0 + 0x48) = D_008590C0;
    *(f32*)(p0 + 0x260) = *(f32*)D_007C2DC0;
    *(f32*)(p0 + 0x264) = *(f32*)D_007C2DC4;
    *(f32*)(p0 + 0x268) = *(f32*)D_007C2DC8;
    *(f32*)(p0 + 0x26C) = *(f32*)D_007C2DCC;
    return p0;
}
/* GimSonicSpring2_Construct was func_0042BB60 (address 0x0042BB60); evidence: analysis/naming/names.csv */
