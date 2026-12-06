// GimAdsorbRing_Construct (SLUS_218.46, 112 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_008588F0[];
extern "C" u8 D_00858920[];
extern "C" void GimRing_Construct(void*);
extern "C" u8* GimAdsorbRing_Construct(u8* p0, s32 p1, s32 p2, f32 f0, f32 f1) {
    GimRing_Construct(p0);
    *(void**)(p0 + 0x1C) = D_008588F0;
    *(void**)(p0 + 0x48) = D_00858920;
    *(u32*)(p0 + 0x1B0) = p2;
    *(f32*)(p0 + 0x1A4) = f0;
    *(f32*)(p0 + 0x1A8) = f1;
    return p0;
}
/* GimAdsorbRing_Construct was func_0041E2B0 (address 0x0041E2B0); evidence: analysis/naming/names.csv */
