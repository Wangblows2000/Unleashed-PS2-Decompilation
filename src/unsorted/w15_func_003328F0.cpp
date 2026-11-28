// func_003328F0 (SLUS_218.46, 116 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007D4FB0[];
extern "C" u32 D_00872F48;
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_00312420(void*, s32);
extern "C" u8* func_001EE370(s32);
extern "C" void func_000F98C0(s32, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" s32 func_003328F0(s32 p0) {
    u32 l20[4];
    func_000DCC90((u8*)&l20, D_007D4FB0);
    func_00312420((u8*)&l20, 0x5F);
    u8* r2 = func_001EE370(D_00872F48);
    func_00312420((u8*)&l20, ((s8)(s32)(r2 + 0x30)));
    func_000F98C0(p0, (u8*)&l20);
    func_000D2760((u8*)&l20, -1);
    return 0;
}
