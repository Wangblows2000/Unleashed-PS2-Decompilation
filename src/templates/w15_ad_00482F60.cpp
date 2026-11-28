// Family template: straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(s32);
extern "C" void func_@A1@(s32, s32);
extern "C" s32 func_@A2@(s32, f32);
extern "C" s32 func_@SELF@(s32 p0) {
    s32 r0 = func_@A0@(p0);
    func_@A1@(r0, 5);
    s32 r2 = func_@A2@(r0, -1.0f);
    return r2;
}
