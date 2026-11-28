// func_002726A0 (SLUS_218.46, 16 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_002F1700(s32);
extern "C" s32 func_002726A0(u8* p0, u8* p1) {
    *(u32*)(p0 + 0x64) = 0;
    *(u32*)(p0 + 0x74) = 0;
    s32 r0 = func_002F1700(*(u32*)(p1 + 0x424));
    return r0;
}
