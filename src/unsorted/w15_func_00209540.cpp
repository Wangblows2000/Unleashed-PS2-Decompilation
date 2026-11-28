// func_00209540 (SLUS_218.46, 84 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_008712B4;
extern "C" s32 func_00164070(s32);
extern "C" void func_0016E2C0(s32, s32);
extern "C" void func_000DCC90(void*, s32);
extern "C" void func_0016E590(s32, void*);
extern "C" s32 func_000D2760(void*, s32);
extern "C" s32 func_00209540(s32 p0) {
    u32 l20[4];
    s32 r0 = func_00164070(p0);
    func_0016E2C0(r0, 2);
    func_000DCC90((u8*)&l20, D_008712B4);
    func_0016E590(r0, (u8*)&l20);
    s32 r4 = func_000D2760((u8*)&l20, -1);
    return r4;
}
