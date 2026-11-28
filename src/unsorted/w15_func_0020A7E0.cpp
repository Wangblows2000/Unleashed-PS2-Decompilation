// func_0020A7E0 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0020A3D0(s32);
extern "C" s32 func_00164070(s32);
extern "C" void func_001856E0(s32, s32);
extern "C" s32 func_0016E510(s32, s32);
extern "C" s32 func_0020A7E0(s32 p0) {
    func_0020A3D0(p0);
    s32 r1 = func_00164070(p0);
    func_001856E0(r1, 0x13);
    s32 r3 = func_0016E510(r1, 1);
    return r3;
}
