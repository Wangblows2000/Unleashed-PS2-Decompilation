// MDebugSelect_vfunc02 (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_000E5920(s32);
extern "C" void func_000E53B0(s32);
extern "C" s32 func_000E59B0();
extern "C" void func_000D3100(s32);
extern "C" void func_000D9040(s32);
extern "C" s32 func_000E5B40(s32);
extern "C" s32 MDebugSelect_vfunc02(s32 p0) {
    s32 r0 = func_000E5920(p0);
    func_000E53B0(r0);
    s32 r2 = func_000E59B0();
    func_000D3100(r2);
    func_000D9040(p0);
    s32 r5 = func_000E5B40(p0);
    return r5;
}
/* MDebugSelect_vfunc02 was func_000F2260 (address 0x000F2260); evidence: analysis/naming/names.csv */
