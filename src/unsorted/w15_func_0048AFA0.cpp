// func_0048AFA0 (SLUS_218.46, 32 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0048AFA0(u8* p0, s32 p1, f32 f0, f32 f1) {
    *(u32*)(p0 + 0x424) = 0;
    *(u32*)(p0 + 0x428) = 1;
    *(u32*)(p0 + 0x42C) = 0;
    *(f32*)(p0 + 0x430) = f0;
    *(f32*)(p0 + 0x434) = f1;
    *(u32*)(p0 + 0x47C) = p1;
}
