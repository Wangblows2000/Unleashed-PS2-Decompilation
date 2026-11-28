// func_00185D00 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00870BD4;
extern "C" void func_000DCC90(void*, s32);
extern "C" void func_0016E5E0(s32, void*, f32);
extern "C" s32 func_000D2760(void*, s32);
extern "C" s32 func_00185D00(s32 p0) {
    u32 l20[4];
    func_000DCC90((u8*)&l20, D_00870BD4);
    func_0016E5E0(p0, (u8*)&l20, 0.0f);
    s32 r2 = func_000D2760((u8*)&l20, -1);
    return r2;
}
