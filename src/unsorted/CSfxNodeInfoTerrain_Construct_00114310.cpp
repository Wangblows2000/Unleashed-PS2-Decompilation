// CSfxNodeInfoTerrain_Construct (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084B050[];
extern "C" void CSfxNodeInfo_Construct(void*);
extern "C" u8* CSfxNodeInfoTerrain_Construct(u8* p0) {
    CSfxNodeInfo_Construct(p0);
    *(void**)(p0 + 0x60) = D_0084B050;
    *(u32*)(p0 + 0x70) = 0;
    *(u32*)(p0 + 0x74) = 0;
    *(u32*)(p0 + 0x78) = 0;
    *(u32*)(p0 + 0x7C) = 0;
    *(u32*)(p0 + 0x80) = -1;
    return p0;
}
/* CSfxNodeInfoTerrain_Construct was func_00114310 (address 0x00114310); evidence: analysis/naming/names.csv */
