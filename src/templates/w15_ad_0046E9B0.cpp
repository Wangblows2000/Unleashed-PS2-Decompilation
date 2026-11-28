// Family template: straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A0@[];
extern "C" u8 D_@A1@[];
extern "C" u8 D_@A2@[];
extern "C" s32 func_@A3@(void*, void*, void*, s32);
extern "C" s32 func_@SELF@(u8* p0, s32 p1) {
    func_@A3@(p0 + 0x430, D_@A0@, D_@A1@, p1);
    s32 r1 = func_@A3@(p0 + 0x430, D_@A2@, D_@A1@, p1);
    return r1;
}
