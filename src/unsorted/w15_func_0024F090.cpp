// func_0024F090 (SLUS_218.46, 52 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_0024F100(s32);
extern "C" u8* func_0042D110();
extern "C" void func_0024F090(s32 p0) {
    s32 r0 = func_0024F100(p0);
    u8* r1 = func_0042D110();
    *(u32*)(r1 + 0x8) = (*(u32*)(r1 + 0x8) + r0);
}
