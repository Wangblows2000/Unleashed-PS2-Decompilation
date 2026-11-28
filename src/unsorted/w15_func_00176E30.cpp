// func_00176E30 (SLUS_218.46, 88 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084BDE0[];
extern "C" void func_00176CF0(void*, s32);
extern "C" void func_00176C80(void*, s32);
extern "C" u8* func_00176E30(u8* p0) {
    func_00176CF0(p0, -5);
    *(void**)p0 = D_0084BDE0;
    *(u8*)(p0 + 0x71) = 0;
    *(u8*)(p0 + 0x72) = 0;
    func_00176C80(p0, 8);
    func_00176C80(p0, 9);
    return p0;
}
