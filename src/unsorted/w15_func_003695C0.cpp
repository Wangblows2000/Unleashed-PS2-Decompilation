// func_003695C0 (SLUS_218.46, 88 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_00420340(s32);
extern "C" void func_0036BAE0(s32, s32, void*, void*);
extern "C" s32 func_0036C240(s32, s32, s32);
extern "C" s32 func_003695C0(s32 p0, s32 p1) {
    u32 l3C;
    u32 l38;
    u8* r0 = func_00420340(p0);
    *(u32*)(r0 + 0x36A4) = p1;
    func_0036BAE0(p0, p1, (u8*)&l3C, (u8*)&l38);
    s32 r2 = func_0036C240(p0, l3C, l38);
    return r2;
}
