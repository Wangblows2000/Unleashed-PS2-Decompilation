// func_00206920 (SLUS_218.46, 100 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007C2DE0[];
extern "C" u32 D_00871290;
extern "C" s32 func_00164070(s32);
extern "C" void func_0016EA50(s32, void*);
extern "C" void func_000DCC90(void*, s32);
extern "C" void func_0016E5A0(s32, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" s32 func_001856E0(s32, s32);
extern "C" s32 func_00206920(s32 p0) {
    u32 l20[4];
    s32 r0 = func_00164070(p0);
    func_0016EA50(r0, D_007C2DE0);
    func_000DCC90((u8*)&l20, D_00871290);
    func_0016E5A0(r0, (u8*)&l20);
    func_000D2760((u8*)&l20, -1);
    s32 r5 = func_001856E0(r0, 0x13);
    return r5;
}
