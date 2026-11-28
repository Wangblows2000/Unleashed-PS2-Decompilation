// func_0039ED50 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003B1580(s32, s32);
extern "C" void func_003B1420(s32, s32);
extern "C" s32 func_0039ED50(u8* p0, u8* p1) {
    u32 t0 = *(u32*)(p1 + 0x10);
    u32 t1 = *(u32*)(p0 + 0x50);
    func_003B1580(t1, t0);
    u32 t3 = *(u32*)(p0 + 0x50);
    func_003B1420(t3, t0);
    return 1;
}
