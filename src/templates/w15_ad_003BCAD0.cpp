// Family template: straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void*);
extern "C" void func_@A1@(void*);
extern "C" void func_@A2@(s32, f32);
extern "C" void func_@A3@(s32, f32);
extern "C" s32 func_@A4@(s32, s32);
extern "C" s32 func_@A5@(s32, s32);
extern "C" s32 func_@SELF@(u8* p0) {
    s32 r0 = func_@A0@(p0);
    func_@A1@(p0);
    func_@A2@(r0, 0.0f);
    func_@A3@(r0, 0.0f);
    s32 r4 = func_@A0@(p0);
    s32 r5 = func_@A4@(r4, 0);
    *(u8*)(p0 + 0xE0) = r5;
    s32 r6 = func_@A0@(p0);
    s32 r7 = func_@A5@(r6, 0);
    return r7;
}
