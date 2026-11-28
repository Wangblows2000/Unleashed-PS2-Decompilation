// func_00249620 (SLUS_218.46, 20 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00249620(u8* p0) {
    *(u16*)(p0 + 0x438) = (*(u16*)(p0 + 0x438) | 0x800);
    *(u32*)(p0 + 0x3D4) = 0;
}
