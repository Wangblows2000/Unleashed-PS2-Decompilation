// func_0028F450 (SLUS_218.46, 60 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0028F490();
extern "C" s32 func_0028F4E0(f32, f32);
extern "C" s32 func_0028F450(f32 f0, f32 f1) {
    func_0028F490();
    s32 r1 = func_0028F4E0(f0, f1);
    return r1;
}
