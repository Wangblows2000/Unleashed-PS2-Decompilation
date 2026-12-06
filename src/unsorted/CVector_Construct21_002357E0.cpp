// CVector_Construct21 (SLUS_218.46, 96 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F94C0(void*);
extern "C" u8* CVector_Construct21(u8* p0) {
    *(void**)(p0 + 0x1C) = D_0084A2C0;
    func_001F94C0(p0 + 0x10);
    *(void**)(p0 + 0x2C) = D_0084A2C0;
    func_001F94C0(p0 + 0x20);
    *(void**)(p0 + 0x3C) = D_0084A2C0;
    func_001F94C0(p0 + 0x30);
    return p0;
}
/* CVector_Construct21 was func_002357E0 (address 0x002357E0); evidence: analysis/naming/names.csv */
