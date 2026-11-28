// func_00377600 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00854F80[];
extern "C" void func_00176CF0(void*, s32);
extern "C" u8* func_00377600(u8* p0) {
    func_00176CF0(p0, -1);
    *(void**)p0 = D_00854F80;
    *(u32*)(p0 + 0x70) = 0x3F800000;
    *(u8*)(p0 + 0x74) = 1;
    return p0;
}
