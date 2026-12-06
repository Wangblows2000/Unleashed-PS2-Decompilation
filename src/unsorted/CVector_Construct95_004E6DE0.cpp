// CVector_Construct95 (SLUS_218.46, 152 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F94C0(void*);
extern "C" void func_00216C70(void*);
extern "C" u8* CVector_Construct95(u8* p0) {
    *(u32*)(p0 + 0x4) = 0;
    *(u32*)(p0 + 0x8) = 0;
    *(u32*)(p0 + 0xC) = 0;
    *(void**)(p0 + 0x1C) = D_0084A2C0;
    func_001F94C0(p0 + 0x10);
    *(void**)(p0 + 0x2C) = D_0084A2C0;
    func_001F94C0(p0 + 0x20);
    *(void**)(p0 + 0x3C) = D_0084A2C0;
    func_001F94C0(p0 + 0x30);
    *(void**)(p0 + 0x4C) = D_0084A2C0;
    func_001F94C0(p0 + 0x40);
    *(u8*)(p0 + 0x50) = 0;
    *(u8*)(p0 + 0x51) = 0;
    *(u8*)(p0 + 0x52) = 0;
    *(u32*)(p0 + 0x54) = 0;
    func_00216C70(p0 + 0x58);
    return p0;
}
/* CVector_Construct95 was func_004E6DE0 (address 0x004E6DE0); evidence: analysis/naming/names.csv */
