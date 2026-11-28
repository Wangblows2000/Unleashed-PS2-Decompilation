// func_002F37E0 (SLUS_218.46, 32 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_002F37E0(u8* p0) {
    return (*(u8*)(p0 + 0x3) | (((s32)*(u16*)p0 << 16) | ((s32)*(u8*)(p0 + 0x2) << 8)));
}
