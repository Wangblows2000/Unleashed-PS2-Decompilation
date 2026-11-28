// func_004AC760 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00343390(s32, s32);
extern "C" void func_004AC760(u8* p0, u8* p1) {
    *(u32*)(p1 + 0x18) = -1;
    *(u32*)(p1 + 0x1C) = -1;
    func_00343390(*(u32*)(p0 + 0x2EC), *(u32*)(p1 + 0x20));
    *(u32*)(p1 + 0x20) = -1;
}
