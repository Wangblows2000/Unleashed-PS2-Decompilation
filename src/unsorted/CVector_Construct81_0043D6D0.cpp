// CVector_Construct81 (SLUS_218.46, 116 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084C960[];
extern "C" u8 D_008593E0[];
extern "C" u8 D_0084A2C0[];
extern "C" void CVector_Construct82();
extern "C" void CVector_Destruct14();
extern "C" void func_001733B0(void*);
extern "C" void func_001F94C0(void*);
extern "C" void __construct_array(void*, void*, void*, s32, s32);
extern "C" u8* CVector_Construct81(u8* p0) {
    func_001733B0(p0);
    *(void**)p0 = D_0084C960;
    *(void**)p0 = D_008593E0;
    *(void**)(p0 + 0xBC) = D_0084A2C0;
    func_001F94C0(p0 + 0xB0);
    __construct_array(p0 + 0xE0, (u8*)CVector_Construct82, (u8*)CVector_Destruct14, 0xC0, 2);
    return p0;
}
/* CVector_Construct81 was func_0043D6D0 (address 0x0043D6D0); evidence: analysis/naming/names.csv */
