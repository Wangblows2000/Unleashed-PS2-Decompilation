// func_001776D0 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00164070(s32);
extern "C" void func_0016E2C0(s32, s32);
extern "C" s32 func_00183660(s32);
extern "C" s32 func_001776D0(s32 p0) {
    s32 r0 = func_00164070(p0);
    func_0016E2C0(r0, 5);
    s32 r2 = func_00164070(p0);
    s32 r3 = func_00183660(r2);
    return r3;
}
