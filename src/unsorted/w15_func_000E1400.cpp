// func_000E1400 (SLUS_218.46, 120 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000E1480(void*);
extern "C" void func_000E14B0(void*);
extern "C" void func_000E14D0(void*);
extern "C" void func_0067ECC8(void*, s32, s32);
extern "C" void func_000E1400(u8* p0) {
    func_000E1480(p0);
    func_000E14B0(p0);
    func_000E14D0(p0);
    func_0067ECC8(p0 + 0xC4, 0, 0x14);
    func_0067ECC8(p0 + 0xD8, 0, 0x10);
    func_0067ECC8(p0 + 0xE8, 0, 0x10);
    *(u32*)(p0 + 0xF8) = -1;
    *(u8*)(p0 + 0xFC) = 0;
    *(u8*)(p0 + 0xFD) = 0;
    *(u8*)(p0 + 0xFE) = 0;
}
