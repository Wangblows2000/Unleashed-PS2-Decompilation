// func_002325A0 (SLUS_218.46, 84 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_002332A0(void*);
extern "C" void func_00238EC0(s32, s32);
extern "C" s32 func_00238FC0(s32, s32);
extern "C" s32 func_002325A0(u8* p0, s32 p1, s32 p2, s32 p3, s32 p4) {
    func_002332A0(p0);
    func_00238EC0(*(u32*)(p0 + 0x160), p3);
    s32 r2 = func_00238FC0(*(u32*)(p0 + 0x160), p4);
    return r2;
}
