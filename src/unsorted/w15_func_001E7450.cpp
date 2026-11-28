// func_001E7450 (SLUS_218.46, 60 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001E7490(void*);
extern "C" s32 func_000D6550(s32, s32, s32, s32);
extern "C" void func_001E7450(u8* p0) {
    func_001E7490(p0);
    s32 r1 = func_000D6550(0x180, 0, 0, 0);
    *(u32*)(p0 + 0x12B0) = r1;
}
