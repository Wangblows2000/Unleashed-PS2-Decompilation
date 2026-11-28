// func_001C00C0 (SLUS_218.46, 140 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00870FF0;
extern "C" u32 D_00870FF4;
extern "C" u32 D_00870FF8;
extern "C" void func_000DCC90(void*, s32);
extern "C" void func_0016BD60(s32, void*);
extern "C" s32 func_000D2760(void*, s32);
extern "C" s32 func_001C00C0(s32 p0) {
    u32 l40[4];
    u32 l30[4];
    u32 l20[4];
    func_000DCC90((u8*)&l40, D_00870FF0);
    func_0016BD60(p0, (u8*)&l40);
    func_000D2760((u8*)&l40, -1);
    func_000DCC90((u8*)&l30, D_00870FF4);
    func_0016BD60(p0, (u8*)&l30);
    func_000D2760((u8*)&l30, -1);
    func_000DCC90((u8*)&l20, D_00870FF8);
    func_0016BD60(p0, (u8*)&l20);
    s32 r8 = func_000D2760((u8*)&l20, -1);
    return r8;
}
