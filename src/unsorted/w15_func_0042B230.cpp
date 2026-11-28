// func_0042B230 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0042B7E0(void*, s32);
extern "C" void func_0042B230(u8* p0) {
    *(u8*)(p0 + 0x226) = 1;
    *(u32*)(p0 + 0x228) = 0x3F800000;
    func_0042B7E0(p0, 1);
    *(u8*)(p0 + 0x225) = (*(u8*)(p0 + 0x225) + 1);
}
