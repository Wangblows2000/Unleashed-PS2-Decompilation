// func_002BDB90 (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00202200(s32, s32);
extern "C" s32 func_002021F0(s32, s32);
extern "C" s32 func_002BDB90(u8* p0, s32 p1, s32 p2) {
    func_00202200(*(u32*)(p0 + 0x4), p2);
    s32 r1 = func_002021F0(*(u32*)(p0 + 0x4), p1);
    return r1;
}
