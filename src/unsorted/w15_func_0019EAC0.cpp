// func_0019EAC0 (SLUS_218.46, 56 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_008731D0;
extern "C" s32 func_00168CE0(s32);
extern "C" void func_0018A800(s32);
extern "C" s32 func_00188E80(s32, s32);
extern "C" s32 func_0019EAC0(s32 p0) {
    s32 r0 = func_00168CE0(p0);
    func_0018A800(r0);
    s32 r2 = func_00188E80(r0, D_008731D0);
    return r2;
}
