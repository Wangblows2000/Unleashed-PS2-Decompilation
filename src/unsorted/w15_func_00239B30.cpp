// func_00239B30 (SLUS_218.46, 60 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007C7330[];
extern "C" void func_006819D8(s32, s32);
extern "C" s32 func_006815D0(s32, void*);
extern "C" s32 func_00239B30(s32 p0, s32 p1, s32 p2) {
    func_006819D8(p1, p2);
    s32 r1 = func_006815D0(p1, D_007C7330);
    return r1;
}
