// func_0036A160 (SLUS_218.46, 52 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0036A1A0(s32, s32, void*, void*, void*);
extern "C" s32 func_0036A160(s32 p0, s32 p1) {
    u16 l1E;
    u32 l18;
    u32 l14;
    l18 = 0;
    l14 = 0;
    l1E = 0;
    func_0036A1A0(p0, p1, (u8*)&l18, (u8*)&l1E, (u8*)&l14);
    return l1E;
}
