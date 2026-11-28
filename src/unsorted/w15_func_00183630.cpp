// func_00183630 (SLUS_218.46, 48 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_00183630(u8* p0) {
    *(u8*)(p0 + 0x240) = 0;
    func_001F94C0(p0 + 0x260);
    *(u32*)(p0 + 0x280) = 0;
}
