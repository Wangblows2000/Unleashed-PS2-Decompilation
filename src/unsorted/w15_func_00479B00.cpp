// func_00479B00 (SLUS_218.46, 92 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_003462C0(s32, s32, s32, s32);
extern "C" s32 func_00479B00(u8* p0, s32 p1, s32 p2) {
    func_003462C0(*(u32*)(p0 + 0x198), p1, 0, -1);
    s32 r1 = func_003462C0(*(u32*)(p0 + 0x198), p1, 1, p2);
    return r1;
}
