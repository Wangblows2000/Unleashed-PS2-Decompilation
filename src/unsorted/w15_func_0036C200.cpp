// func_0036C200 (SLUS_218.46, 56 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0067ECC8(void*, s32, s32);
extern "C" void func_0036C200(u8* p0) {
    func_0067ECC8(p0 + 0x8, 0, 0xA000);
    *(u16*)(p0 + 0x8) = 5;
}
