// func_00159F30 (SLUS_218.46, 124 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001191F0(s32, s32, void*);
extern "C" s32 func_00688688(f32);
extern "C" s32 func_0067B470(s32, s32);
extern "C" f32 func_00689188(s32);
extern "C" void func_00116D90(s32, f32);
extern "C" s32 func_00159F30(s32 p0) {
    f32 l3C;
    f32 l38;
    func_001191F0(p0, 2, (u8*)&l3C);
    func_001191F0(p0, 3, (u8*)&l38);
    s32 r2 = func_00688688(l3C);
    s32 r3 = func_00688688(l38);
    s32 r4 = func_0067B470(r2, r3);
    f32 r5 = func_00689188(r4);
    func_00116D90(p0, r5);
    return 1;
}
