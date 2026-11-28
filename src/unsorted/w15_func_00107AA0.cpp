// func_00107AA0 (SLUS_218.46, 44 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00870A24;
extern "C" f32 D_00870A28;
extern "C" f32 D_00870A2C;
extern "C" void func_00107AA0(s32 p0) {
    D_00870A24 = p0;
    D_00870A28 = ((f32)(s32)p0);
    D_00870A2C = (1.0f / ((f32)(s32)p0));
}
