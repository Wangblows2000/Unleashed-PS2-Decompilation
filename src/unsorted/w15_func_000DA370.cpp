// func_000DA370 (SLUS_218.46, 60 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_000DA3B0(s32);
extern "C" s32 func_00504790(s32);
extern "C" s32 func_000DA370(s32 p0, s32 p1) {
    u8* r0 = func_000DA3B0(p0);
    s32 r1 = func_00504790((*(u32*)(r0 + 0x4) + ((s32)(((s32)p1 << 2) + p1) << 4)));
    return r1;
}
