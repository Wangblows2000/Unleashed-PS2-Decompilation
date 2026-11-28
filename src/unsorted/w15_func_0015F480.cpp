// func_0015F480 (SLUS_218.46, 60 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_00160AF0(void*);
extern "C" s32 func_0039C910(void*, s32, s32, s32);
extern "C" s32 func_0015F480(u8* p0) {
    u8* r0 = func_00160AF0(p0 + 0x150);
    s32 r1 = func_0039C910(p0, *(u32*)r0, *(u32*)(r0 + 0x1C), *(u32*)(r0 + 0x20));
    return r1;
}
