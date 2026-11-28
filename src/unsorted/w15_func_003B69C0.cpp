// func_003B69C0 (SLUS_218.46, 56 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007F0760[];
extern "C" void func_00219030(s32, void*, f32, f32);
extern "C" s32 func_003B69C0(u8* p0, u8* p1) {
    func_00219030((*(u32*)(p0 + 0x50) + 452), D_007F0760, *(f32*)(p1 + 0x10), *(f32*)(p1 + 0x14));
    return 1;
}
