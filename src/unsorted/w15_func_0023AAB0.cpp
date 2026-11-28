// func_0023AAB0 (SLUS_218.46, 44 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_0023AAB0(u8* p0) {
    return (*(u8*)(p0 + 0x1) | (((s32)*(u8*)(p0 + 0x2) << 8) | (((s32)*(u8*)(p0 + 0x4) << 24) | ((s32)*(u8*)(p0 + 0x3) << 16))));
}
