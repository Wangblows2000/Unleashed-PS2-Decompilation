// func_001B3F80 (SLUS_218.46, 116 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00870EF8;
extern "C" s32 func_00164070(s32);
extern "C" void func_0016E2C0(s32, s32);
extern "C" void func_000DCC90(void*, s32);
extern "C" void func_0016E590(s32, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" void func_001DC4E0(s32, s32);
extern "C" s32 func_00176D50(s32);
extern "C" s32 func_001B3F80(s32 p0) {
    u32 l30[4];
    s32 r0 = func_00164070(p0);
    func_0016E2C0(r0, 0x6C);
    func_000DCC90((u8*)&l30, D_00870EF8);
    func_0016E590(r0, (u8*)&l30);
    func_000D2760((u8*)&l30, -1);
    func_001DC4E0(r0, 1);
    s32 r6 = func_00176D50(p0);
    return r6;
}
