// CVector_Construct14 (SLUS_218.46, 92 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084F420[];
extern "C" u8 D_0084A2C0[];
extern "C" void func_001733B0(void*);
extern "C" void func_001F94C0(void*);
extern "C" u8* CVector_Construct14(u8* p0) {
    func_001733B0(p0);
    *(void**)p0 = D_0084F420;
    *(void**)(p0 + 0x6C) = D_0084A2C0;
    func_001F94C0(p0 + 0x60);
    *(void**)(p0 + 0x8C) = D_0084A2C0;
    func_001F94C0(p0 + 0x80);
    return p0;
}
/* CVector_Construct14 was func_001F5EE0 (address 0x001F5EE0); evidence: analysis/naming/names.csv */
