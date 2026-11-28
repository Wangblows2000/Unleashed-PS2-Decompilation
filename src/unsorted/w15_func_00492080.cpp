// func_00492080 (SLUS_218.46, 124 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_0087244C;
extern "C" u8* func_00164070(void*);
extern "C" void func_004A0400(void*, s32);
extern "C" void func_000DCC90(void*, s32);
extern "C" void func_0016E580(void*, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" void func_004A04D0(void*);
extern "C" f32 func_0016E3B0(void*);
extern "C" void func_00492080(u8* p0) {
    u32 l30[4];
    u8* r0 = func_00164070(p0);
    *(u32*)(r0 + 0x12CC) = 0;
    func_004A0400(r0, 1);
    func_000DCC90((u8*)&l30, D_0087244C);
    func_0016E580(r0, (u8*)&l30);
    func_000D2760((u8*)&l30, -1);
    func_004A04D0(r0);
    *(u8*)(r0 + 0x12C2) = 0;
    f32 r6 = func_0016E3B0(r0);
    *(f32*)(p0 + 0x68) = r6;
}
