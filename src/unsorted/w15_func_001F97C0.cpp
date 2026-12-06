// CVector_Construct15 (SLUS_218.46, 44 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" u8* CVector_Construct15(u8* p0, u8* p1) {
    *(void**)(p0 + 0xC) = D_0084A2C0;
    *(f32*)p0 = *(f32*)p1;
    *(f32*)(p0 + 0x4) = *(f32*)(p1 + 0x4);
    *(f32*)(p0 + 0x8) = *(f32*)(p1 + 0x8);
    return p0;
}
/* CVector_Construct15 was func_001F97C0 (address 0x001F97C0); evidence: analysis/naming/names.csv */
