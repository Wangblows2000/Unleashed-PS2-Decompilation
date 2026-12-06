// CVector_Construct69 (SLUS_218.46, 104 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F94C0(void*);
extern "C" u8* CVector_Construct69(u8* p0) {
    *(u32*)p0 = 0x42C80000;
    *(u32*)(p0 + 0x4) = 0;
    *(u32*)(p0 + 0x8) = 0x42C80000;
    *(void**)(p0 + 0x2C) = D_0084A2C0;
    func_001F94C0(p0 + 0x20);
    *(u32*)p0 = 0x42C80000;
    *(u32*)(p0 + 0x4) = 0;
    *(u32*)(p0 + 0x8) = 0x42C80000;
    *(u32*)(p0 + 0xC) = 0x42C80000;
    *(u8*)(p0 + 0x10) = 0;
    *(u8*)(p0 + 0x12) = 0;
    *(u32*)(p0 + 0x14) = 0;
    return p0;
}
/* CVector_Construct69 was func_003D9A50 (address 0x003D9A50); evidence: analysis/naming/names.csv */
