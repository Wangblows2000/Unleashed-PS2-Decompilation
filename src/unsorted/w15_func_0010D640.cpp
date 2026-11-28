// func_0010D640 (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0067ECC8(void*, s32, s32);
extern "C" void func_0010D640(u8* p0) {
    func_0067ECC8(p0 + 0x88, 0, 0x3C);
    *(u32*)(p0 + 0x90) = -1;
    *(u32*)(p0 + 0xC0) = 0x5A;
    *(u32*)(p0 + 0xC8) = -1;
}
