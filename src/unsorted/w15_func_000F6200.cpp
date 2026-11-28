// func_000F6200 (SLUS_218.46, 48 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0029DF10(s32);
extern "C" s32 func_0029DF20(s32);
extern "C" s32 func_000F6200(u8* p0) {
    func_0029DF10(*(u32*)(p0 + 0xDC));
    s32 r1 = func_0029DF20(*(u32*)(p0 + 0xDC));
    return r1;
}
