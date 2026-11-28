// func_00240E80 (SLUS_218.46, 28 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00240E80(s32 p0, s32 p1) {
    return ((s32)(((s32)(((s32)((u32)p1 >> 4) << 1) + ((u32)p1 >> 4)) << 1) + 8) << 4);
}
