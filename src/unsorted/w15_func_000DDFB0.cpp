// TextureArchiveData_Construct (SLUS_218.46, 44 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A3D8[];
extern "C" u8* TextureArchiveData_Construct(u8* p0) {
    *(void**)(p0 + 0x18) = D_0084A3D8;
    *(u32*)p0 = 0;
    *(u32*)(p0 + 0x4) = 0;
    *(u32*)(p0 + 0x8) = 0;
    *(u32*)(p0 + 0xC) = 0;
    *(u32*)(p0 + 0x10) = 0;
    *(u32*)(p0 + 0x14) = 0;
    return p0;
}
/* TextureArchiveData_Construct was func_000DDFB0 (address 0x000DDFB0); evidence: analysis/naming/names.csv */
