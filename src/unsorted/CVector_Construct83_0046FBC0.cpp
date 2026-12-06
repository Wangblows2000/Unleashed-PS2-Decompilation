// CVector_Construct83 (SLUS_218.46, 92 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0085A0A0[];
extern "C" u8 D_0084A2C0[];
extern "C" void func_00390FB0(void*);
extern "C" void func_001F94C0(void*);
extern "C" u8* CVector_Construct83(u8* p0) {
    func_00390FB0(p0);
    *(void**)p0 = D_0085A0A0;
    *(void**)(p0 + 0x7C) = D_0084A2C0;
    func_001F94C0(p0 + 0x70);
    *(void**)(p0 + 0x8C) = D_0084A2C0;
    func_001F94C0(p0 + 0x80);
    return p0;
}
/* CVector_Construct83 was func_0046FBC0 (address 0x0046FBC0); evidence: analysis/naming/names.csv */
