// func_004FD220 (SLUS_218.46, 40 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_004F73E0(s32);
extern "C" s32 func_004FD220(s32 p0) {
    u8* r0 = func_004F73E0(p0);
    return ((*(u16*)(r0 + 0x718) & 0x10) != 0);
}
