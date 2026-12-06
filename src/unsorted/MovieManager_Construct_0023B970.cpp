// MovieManager_Construct (SLUS_218.46, 32 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00850E30[];
extern "C" u8* MovieManager_Construct(u8* p0) {
    *(void**)(p0 + 0x8C) = D_00850E30;
    *(u8*)(p0 + 0x8) = 0;
    *(u32*)(p0 + 0x4) = 0;
    *(u8*)p0 = 0;
    return p0;
}
/* MovieManager_Construct was func_0023B970 (address 0x0023B970); evidence: analysis/naming/names.csv */
