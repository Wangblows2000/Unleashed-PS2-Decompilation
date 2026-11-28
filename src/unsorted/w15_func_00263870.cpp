// func_00263870 (SLUS_218.46, 52 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00164070(s32);
extern "C" s32 func_00170A40(s32);
extern "C" s32 func_00185630(s32, f32);
extern "C" s32 func_00263870(s32 p0) {
    s32 r0 = func_00164070(p0);
    s32 r1 = func_00170A40(r0);
    s32 r2 = func_00185630(r1, 50.0f);
    return r2;
}
