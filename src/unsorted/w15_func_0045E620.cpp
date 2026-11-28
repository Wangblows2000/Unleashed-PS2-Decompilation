// func_0045E620 (SLUS_218.46, 88 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000D9530(void*);
extern "C" s32 func_000D9DD0(void*, void*, s32, s32);
extern "C" s32 func_0045E620(u8* p0) {
    func_000D9530(p0 + 0x1F4);
    func_000D9DD0(p0 + 0xC0, p0 + 0x1B4, 0x80000000, 0);
    func_000D9530(p0 + 0x20C);
    s32 r3 = func_000D9DD0(p0 + 0xC0, p0 + 0x1D4, 0x80000000, 0);
    return r3;
}
