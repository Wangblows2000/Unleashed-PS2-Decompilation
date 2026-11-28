// func_008E8100 (PS2ROOT/BIN/ENM_DAY.BIN, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_008E8310(s32);
extern "C" void func_001F7BD0(s32, s32, s32);
extern "C" void func_008E8410(s32);
extern "C" s32 func_008E8420(s32);
extern "C" s32 func_008E8100(s32 p0) {
    func_008E8310(p0);
    func_001F7BD0(p0, 2, 0x10003E8);
    func_008E8410(p0);
    s32 r3 = func_008E8420(p0);
    return r3;
}
