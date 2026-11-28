// func_0025E800 (SLUS_218.46, 124 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0054D6C0(void*);
extern "C" void func_001F17F0(void*);
extern "C" void func_0025E9D0(void*, void*, void*);
extern "C" void func_0025E980(void*, void*, void*);
extern "C" void func_0025E8D0(void*, void*, void*);
extern "C" s32 func_0025E880(void*, void*, void*);
extern "C" s32 func_0025E800(u8* p0, s32 p1, u8* p2) {
    u32 l60[4];
    u32 l50[4];
    u32 l40[4];
    u32 l30[4];
    func_0054D6C0((u8*)&l40);
    func_001F17F0((u8*)&l30);
    func_0025E9D0((u8*)&l30, (u8*)&l50, p2);
    func_0025E980(p0, (u8*)&l40, (u8*)&l30);
    func_0025E8D0(p0 + 0x10, (u8*)&l50, p2 + 0x10);
    s32 r5 = func_0025E880(p0 + 0x20, (u8*)&l60, p2 + 0x20);
    return r5;
}
