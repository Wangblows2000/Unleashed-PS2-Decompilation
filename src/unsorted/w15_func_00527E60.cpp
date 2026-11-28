// func_00527E60 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00536BF0(f32, f32, f32, f32);
extern "C" s32 func_00536CE0();
extern "C" s32 func_00527E60(f32 f0, f32 f1, f32 f2, f32 f3) {
    func_00536BF0(f0, f1, (255.0f * (1.0f - f3)), (255.0f * (1.0f - f2)));
    s32 r1 = func_00536CE0();
    return r1;
}
