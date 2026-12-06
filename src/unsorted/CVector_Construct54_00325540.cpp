// CVector_Construct54 (SLUS_218.46, 132 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_007C2DD0[];
extern "C" void func_001F9760(void*, void*);
extern "C" u8* CVector_Construct54(u8* p0) {
    *(u8*)p0 = 0;
    *(u8*)(p0 + 0x1) = 0;
    *(u32*)(p0 + 0x4) = 0;
    *(void**)(p0 + 0x1C) = D_0084A2C0;
    func_001F9760(p0 + 0x10, D_007C2DD0);
    *(void**)(p0 + 0x2C) = D_0084A2C0;
    func_001F9760(p0 + 0x20, D_007C2DD0);
    *(void**)(p0 + 0x3C) = D_0084A2C0;
    func_001F9760(p0 + 0x30, D_007C2DD0);
    return p0;
}
/* CVector_Construct54 was func_00325540 (address 0x00325540); evidence: analysis/naming/names.csv */
