// func_00929330 (PS2ROOT/BIN/ENM_DAY.BIN, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00929520(s32, s32);
extern "C" s32 func_0090E1F0(s32, f32);
extern "C" s32 func_00929330(s32 p0, f32 f0) {
    func_00929520(p0, 0);
    s32 r1 = func_0090E1F0(p0, f0);
    return r1;
}
