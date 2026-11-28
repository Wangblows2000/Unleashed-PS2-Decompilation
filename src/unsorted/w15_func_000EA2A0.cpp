// func_000EA2A0 (SLUS_218.46, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_000EA300(void*);
extern "C" s32 func_000EA2F0(void*);
extern "C" void func_000F1CC0(s32, s32, s32);
extern "C" s32 func_000EA2A0(s32 p0) {
    u32 l3C;
    u32 l38;
    s32 r0 = func_000EA300((u8*)&l3C);
    s32 r1 = func_000EA2F0((u8*)&l38);
    func_000F1CC0(p0, r0, r1);
    return p0;
}
