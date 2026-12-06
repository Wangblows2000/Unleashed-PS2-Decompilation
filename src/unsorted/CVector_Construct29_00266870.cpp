// CVector_Construct29 (SLUS_218.46, 128 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F9760(void*, void*);
extern "C" u8* CVector_Construct29(u8* p0, u8* p1) {
    *(u8*)p0 = *(u8*)p1;
    *(u8*)(p0 + 0x1) = *(u8*)(p1 + 0x1);
    *(f32*)(p0 + 0x4) = *(f32*)(p1 + 0x4);
    *(void**)(p0 + 0x1C) = D_0084A2C0;
    func_001F9760(p0 + 0x10, p1 + 0x10);
    *(f32*)(p0 + 0x20) = *(f32*)(p1 + 0x20);
    *(f32*)(p0 + 0x24) = *(f32*)(p1 + 0x24);
    *(f32*)(p0 + 0x28) = *(f32*)(p1 + 0x28);
    *(f32*)(p0 + 0x2C) = *(f32*)(p1 + 0x2C);
    return p0;
}
/* CVector_Construct29 was func_00266870 (address 0x00266870); evidence: analysis/naming/names.csv */
