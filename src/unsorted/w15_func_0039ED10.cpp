// func_0039ED10 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003B1580(s32);
extern "C" s32 func_003B1420(s32, s32);
extern "C" s32 func_0039ED10(u8* p0, s32 p1) {
    func_003B1580(*(u32*)(p0 + 0x50));
    s32 r1 = func_003B1420(*(u32*)(p0 + 0x50), p1);
    return r1;
}
