// func_00252950 (SLUS_218.46, 24 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00252950(u8* p0, f32 f0, f32 f1, f32 f2) {
    *(u32*)p0 = 1;
    *(f32*)(p0 + 0x4) = f0;
    *(f32*)(p0 + 0x8) = f1;
    *(f32*)(p0 + 0xC) = f2;
}
