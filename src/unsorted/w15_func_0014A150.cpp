// func_0014A150 (SLUS_218.46, 48 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_0014A580(s32, s32, void*, void*, s32);
extern "C" void func_0014A150(s32 p0, s32 p1) {
    u32 l1C;
    u32 l18;
    u8* r0 = func_0014A580(p0, p1, (u8*)&l1C, (u8*)&l18, 1);
    *(u32*)(r0 + 0x8) = (*(u32*)(r0 + 0x8) + 1);
}
