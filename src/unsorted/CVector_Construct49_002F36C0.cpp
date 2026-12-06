// CVector_Construct49 (SLUS_218.46, 116 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F94C0(void*);
extern "C" u8* CVector_Construct49(u8* p0) {
    *(void**)(p0 + 0x2C) = D_0084A2C0;
    func_001F94C0(p0 + 0x20);
    *(u32*)p0 = 0;
    *(u32*)(p0 + 0x4) = 0;
    *(u32*)(p0 + 0x8) = 1;
    *(u32*)(p0 + 0xC) = 0;
    *(u8*)(p0 + 0x10) = 0;
    *(u8*)(p0 + 0x16) = 0;
    *(u8*)(p0 + 0x12) = 0;
    *(u8*)(p0 + 0x11) = 0;
    *(u8*)(p0 + 0x13) = 0;
    *(u8*)(p0 + 0x14) = 0;
    *(u8*)(p0 + 0x15) = 0;
    *(u32*)(p0 + 0x20) = 0;
    *(u32*)(p0 + 0x24) = 0;
    *(u32*)(p0 + 0x28) = 0;
    return p0;
}
/* CVector_Construct49 was func_002F36C0 (address 0x002F36C0); evidence: analysis/naming/names.csv */
