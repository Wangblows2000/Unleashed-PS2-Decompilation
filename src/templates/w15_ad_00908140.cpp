// Family template: straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A0@[];
extern "C" void func_@A1@(s32, s32, s32);
extern "C" s32 func_@A2@(s32, void*);
extern "C" s32 func_@SELF@(s32 p0) {
    func_@A1@(p0, 2, 0x10003E8);
    s32 r1 = func_@A2@(p0, D_@A0@);
    return r1;
}
