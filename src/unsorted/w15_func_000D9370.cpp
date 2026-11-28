// func_000D9370 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00878100[];
extern "C" u8 D_00878140[];
extern "C" void func_005182E0(void*);
extern "C" void func_001F9E20(void*, void*);
extern "C" s32 func_001FA490(void*, void*);
extern "C" s32 func_000D9370() {
    u32 l10[16];
    func_005182E0(D_00878100);
    func_001F9E20((u8*)&l10, D_00878100);
    s32 r2 = func_001FA490(D_00878140, (u8*)&l10);
    return r2;
}
