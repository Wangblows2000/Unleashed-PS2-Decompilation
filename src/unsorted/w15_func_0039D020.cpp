// func_0039D020 (SLUS_218.46, 124 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007EF9E8[];
extern "C" u8 D_007EF9F0[];
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_00312420(void*, s32);
extern "C" void func_00232C20(void*, void*);
extern "C" void func_000F98C0(s32, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" s32 func_0039D020(s32 p0, s32 p1, u8* p2) {
    u32 l30[4];
    func_000DCC90((u8*)&l30, D_007EF9E8);
    func_00312420((u8*)&l30, ((s8)(s32)(p2 + 0x31)));
    func_00232C20((u8*)&l30, D_007EF9F0);
    func_000F98C0(p0, (u8*)&l30);
    func_000D2760((u8*)&l30, -1);
    return 0;
}
