// func_002405A0 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000E0C30(void*);
extern "C" u8* func_002405A0(u8* p0) {
    *(u32*)p0 = 0;
    *(u32*)(p0 + 0x4) = 0;
    func_000E0C30(p0 + 0x10);
    *(u32*)(p0 + 0x70) = 0;
    *(u32*)(p0 + 0x7C) = 0;
    *(u32*)(p0 + 0x80) = 0;
    *(u32*)(p0 + 0x74) = 0;
    *(u32*)(p0 + 0x78) = 0;
    return p0;
}
