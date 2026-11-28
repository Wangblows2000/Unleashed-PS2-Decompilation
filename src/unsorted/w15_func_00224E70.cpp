// func_00224E70 (SLUS_218.46, 32 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00681890();
extern "C" u8* func_00224E70(u8* p0) {
    *(u32*)p0 = 0;
    *(u32*)(p0 + 0x4) = 0;
    *(u32*)(p0 + 0x8) = 0;
    *(void**)(p0 + 0xC) = (u8*)func_00681890;
    return p0;
}
