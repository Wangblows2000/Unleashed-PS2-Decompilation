// func_0020B620 (SLUS_218.46, 56 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00164070(s32);
extern "C" void func_00185C20(s32);
extern "C" s32 func_001856E0(s32, s32);
extern "C" s32 func_0020B620(s32 p0) {
    s32 r0 = func_00164070(p0);
    func_00185C20(r0);
    s32 r2 = func_001856E0(r0, 0x13);
    return r2;
}
