// CStageDisplay_vfunc02 (SLUS_218.46, 152 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0075A1A0[];
extern "C" u8 D_0075A1B0[];
extern "C" u8 D_0075A1C0[];
extern "C" u8 D_0075A1D0[];
extern "C" s32 func_000D2990(void*, void*, s32, void*, s32);
extern "C" s32 CStageDisplay_vfunc02(u8* p0) {
    func_000D2990(p0 + 0x1C4, p0, 2, D_0075A1A0, 0);
    func_000D2990(p0 + 0x1F0, p0, 6, D_0075A1B0, 0x7FFFFFFF);
    func_000D2990(p0 + 0x274, p0, 2, D_0075A1C0, 0xC8);
    s32 r3 = func_000D2990(p0 + 0x2A0, p0, 6, D_0075A1D0, 0x7FFFFFFF);
    return r3;
}
/* CStageDisplay_vfunc02 was func_0010FAD0 (address 0x0010FAD0); evidence: analysis/naming/names.csv */
