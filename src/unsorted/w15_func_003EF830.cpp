// func_003EF830 (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00420340(void*);
extern "C" s32 func_00420550(s32);
extern "C" s32 func_0041FB40(s32, s32);
extern "C" s32 func_003EF830(u8* p0) {
    s32 r0 = func_00420340(p0);
    s32 r1 = func_00420550(r0);
    s32 r2 = func_0041FB40(r1, *(u16*)(p0 + 0x1E6));
    return (((r2 != 0) ^ 0x1) & 0xFF);
}
