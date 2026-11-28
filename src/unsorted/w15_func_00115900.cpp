// func_00115900 (SLUS_218.46, 28 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0087F7BC[];
extern "C" void func_00115900(u8* p0) {
    *(u32*)(p0 + 0xC) = 0;
    *(u32*)(p0 + 0x10) = 0;
    u32 t2 = *(u32*)D_0087F7BC;
    *(u32*)(p0 + 0x18) = t2;
    *(u32*)(p0 + 0x1C) = t2;
}
