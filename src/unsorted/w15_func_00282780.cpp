// func_00282780 (SLUS_218.46, 52 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" f32 func_002817F0(s32);
extern "C" void func_0028BFA0(void*, void*, void*, f32);
extern "C" s32 func_00282780(u8* p0) {
    u32 l1C;
    u32 l18;
    u32 l14;
    f32 r0 = func_002817F0(*(u32*)(p0 + 0x34));
    func_0028BFA0((u8*)&l1C, (u8*)&l18, (u8*)&l14, r0);
    return l1C;
}
