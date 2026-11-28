// func_0024F0D0 (SLUS_218.46, 48 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_0042D110(s32);
extern "C" void func_0024F0D0(s32 p0) {
    u8* r0 = func_0042D110(p0);
    *(u32*)(r0 + 0x8) = (*(u32*)(r0 + 0x8) + p0);
}
