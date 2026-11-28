// func_002AF0C0 (SLUS_218.46, 160 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0027A070(void*, f32);
extern "C" void func_0027CEC0(void*, f32);
extern "C" void func_002797D0(void*, s32, s32, s32);
extern "C" s32 func_0027CA10(void*, s32, s32, s32);
extern "C" s32 func_002AF0C0(u8* p0, s32 p1, s32 p2, s32 p3, s32 p4, s32 p5) {
    *(u32*)p0 = p5;
    func_0027A070(p0 + 0x30, 0.0f);
    func_0027CEC0(p0 + 0x70, 0.0f);
    func_002797D0(p0 + 0x30, p1, p2, p5);
    s32 r3 = func_0027CA10(p0 + 0x70, p3, p4, p5);
    return r3;
}
