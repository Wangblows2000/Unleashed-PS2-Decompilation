// func_0034DA10 (SLUS_218.46, 148 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00525660(s32);
extern "C" void func_005256E0(s32, s32);
extern "C" void func_00525710(s32, s32, s32, s32);
extern "C" void func_00525760(s32, s32);
extern "C" void func_00525A30(s32, s32, s32, f32);
extern "C" s32 func_00525EC0();
extern "C" s32 func_0034DA10(s32 p0, s32 p1, s32 p2, s32 p3, f32 f0, f32 f1) {
    func_00525660(1);
    func_005256E0(p2, p3);
    func_00525710(0, 0, 0, 0);
    func_00525760(2, 1);
    func_00525A30(1, p1, 4, f1);
    s32 r5 = func_00525EC0();
    return r5;
}
