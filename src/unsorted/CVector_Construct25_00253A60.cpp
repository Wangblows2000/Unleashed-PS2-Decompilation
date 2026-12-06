// CVector_Construct25 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F94C0(void*);
extern "C" void func_00253AA0(void*);
extern "C" u8* CVector_Construct25(u8* p0) {
    *(void**)(p0 + 0x5C) = D_0084A2C0;
    func_001F94C0(p0 + 0x50);
    func_00253AA0(p0);
    return p0;
}
/* CVector_Construct25 was func_00253A60 (address 0x00253A60); evidence: analysis/naming/names.csv */
