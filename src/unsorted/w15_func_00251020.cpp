// func_00251020 (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_001EF220(void*);
extern "C" void func_003EC720(void*, s32, void*, void*, s32);
extern "C" s32 func_00251020(u8* p0, u8* p1) {
    s32 r0 = func_001EF220(p0);
    func_003EC720(p0 + 0x1200, *(u32*)(p1 + 0x10), p1 + 0x20, p1 + 0x30, r0);
    return 1;
}
