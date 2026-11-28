// func_00177F20 (SLUS_218.46, 84 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00870B7C;
extern "C" void func_000DCC90(void*, s32);
extern "C" s32 func_00164070(s32);
extern "C" void func_0016E5A0(s32, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" s32 func_00176E00(s32);
extern "C" s32 func_00177F20(s32 p0) {
    u32 l20[4];
    func_000DCC90((u8*)&l20, D_00870B7C);
    s32 r1 = func_00164070(p0);
    func_0016E5A0(r1, (u8*)&l20);
    func_000D2760((u8*)&l20, -1);
    s32 r4 = func_00176E00(p0);
    return r4;
}
