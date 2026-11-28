// func_003C4490 (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_008731C4;
extern "C" s32 func_00164070(s32);
extern "C" void func_003C44E0(s32);
extern "C" s32 func_00188E80(s32, s32);
extern "C" s32 func_003C4490(s32 p0) {
    s32 r0 = func_00164070(p0);
    func_003C44E0(p0);
    s32 r2 = func_00188E80(r0, D_008731C4);
    return r2;
}
