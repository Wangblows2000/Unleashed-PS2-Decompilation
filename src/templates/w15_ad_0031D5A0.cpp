// Family template: straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(s32, s32, void*);
extern "C" s32 func_@A1@(s32, void*);
extern "C" s32 func_@SELF@(s32 p0, u8* p1, s32 p2) {
    func_@A0@(p2, *(u32*)p1, p1 + 0x20);
    s32 r1 = func_@A1@(p0, p1 + 0x20);
    return r1;
}
