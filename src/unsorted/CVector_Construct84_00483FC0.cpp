// CVector_Construct84 (SLUS_218.46, 92 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0085A7E0[];
extern "C" u8 D_0084A2C0[];
extern "C" void func_00390FB0(void*);
extern "C" void func_001F94C0(void*);
extern "C" u8* CVector_Construct84(u8* p0) {
    func_00390FB0(p0);
    *(void**)p0 = D_0085A7E0;
    *(void**)(p0 + 0xBC) = D_0084A2C0;
    func_001F94C0(p0 + 0xB0);
    *(void**)(p0 + 0xDC) = D_0084A2C0;
    func_001F94C0(p0 + 0xD0);
    return p0;
}
/* CVector_Construct84 was func_00483FC0 (address 0x00483FC0); evidence: analysis/naming/names.csv */
