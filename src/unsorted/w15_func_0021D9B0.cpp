// func_0021D9B0 (SLUS_218.46, 36 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_002864C0(s32);
extern "C" s32 func_0021D9B0(s32 p0) {
    u8* r0 = func_002864C0(p0);
    return (*(u32*)(r0 + 0xB0) != 0);
}
