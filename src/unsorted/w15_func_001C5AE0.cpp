// func_001C5AE0 (SLUS_218.46, 108 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00871050;
extern "C" void func_001D81D0(s32, f32);
extern "C" void func_001C3E20(void*, s32, s32, s32, f32);
extern "C" void func_000DCC90(void*, s32);
extern "C" void func_0016B760(void*, void*);
extern "C" s32 func_000D2760(void*, s32);
extern "C" s32 func_001C5AE0(u8* p0) {
    u32 l20[4];
    func_001D81D0(*(u32*)(p0 + 0x170), 10.0f);
    func_001C3E20(p0, 0, 0, 1, 0.0f);
    func_000DCC90((u8*)&l20, D_00871050);
    func_0016B760(p0, (u8*)&l20);
    s32 r4 = func_000D2760((u8*)&l20, -1);
    return r4;
}
