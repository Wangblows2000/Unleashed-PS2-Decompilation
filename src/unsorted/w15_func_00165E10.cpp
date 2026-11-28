// func_00165E10 (SLUS_218.46, 108 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00165EA0(s32);
extern "C" void func_001660B0(s32, s32);
extern "C" void func_00165E90(void*, s32);
extern "C" void func_00165E80(void*, s32);
extern "C" void func_00165770(s32, s32, s32);
extern "C" s32 func_00165E10(s32 p0, s32 p1) {
    u32 l3C;
    u32 l38;
    s32 r0 = func_00165EA0(p1);
    func_001660B0(p0, r0);
    func_00165E90((u8*)&l3C, p1);
    func_00165E80((u8*)&l38, p1);
    func_00165770(p0, l3C, l38);
    return p0;
}
