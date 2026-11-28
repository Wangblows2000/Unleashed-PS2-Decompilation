// func_00163F10 (SLUS_218.46, 112 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000F98C0(void*, s32);
extern "C" s32 func_001640B0(s32);
extern "C" void func_001620C0(s32, s32, void*, f32);
extern "C" void func_000D2760(void*, s32);
extern "C" s32 func_00163F10(s32 p0, s32 p1, s32 p2, f32 f0) {
    u32 l40[4];
    func_000F98C0((u8*)&l40, p2);
    s32 r1 = func_001640B0(p1);
    func_001620C0(p0, r1, (u8*)&l40, f0);
    func_000D2760((u8*)&l40, -1);
    return 0;
}
