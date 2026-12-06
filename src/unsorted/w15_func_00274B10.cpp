// CVector_Construct31 (SLUS_218.46, 100 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00850F30[];
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_00850F40[];
extern "C" void func_001F94C0(void*);
extern "C" u8* CVector_Construct31(u8* p0) {
    *(void**)(p0 + 0x30) = D_00850F30;
    *(void**)(p0 + 0x1C) = D_0084A2C0;
    func_001F94C0(p0 + 0x10);
    *(u32*)p0 = -1;
    *(u32*)(p0 + 0x2C) = 0;
    *(void**)(p0 + 0x30) = D_00850F40;
    *(u32*)(p0 + 0x40) = 6;
    return p0;
}
/* CVector_Construct31 was func_00274B10 (address 0x00274B10); evidence: analysis/naming/names.csv */
