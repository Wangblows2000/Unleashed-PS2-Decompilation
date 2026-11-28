// func_0047AFB0 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00766400[];
extern "C" void func_0043CA00(void*, s32);
extern "C" void func_0047AFB0(u8* p0, s32 p1) {
    func_0043CA00(p0 + 0x4C0, ((s32)(D_00766400) + ((s32)p1 << 5)));
    *(u32*)(p0 + 0x510) = p1;
}
