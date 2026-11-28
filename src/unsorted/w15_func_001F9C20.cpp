// func_001F9C20 (SLUS_218.46, 36 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001F9C20(u8* p0, s32 p1, u8* p2) {
    *(f32*)(p0 + ((s32)p1 << 2)) = *(f32*)p2;
    *(f32*)((p0 + ((s32)p1 << 2)) + 0x10) = *(f32*)(p2 + 0x4);
    *(f32*)((p0 + ((s32)p1 << 2)) + 0x20) = *(f32*)(p2 + 0x8);
}
