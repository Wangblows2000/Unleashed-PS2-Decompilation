// func_003F4700 (SLUS_218.46, 188 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_000FD9C0(s32, s32);
extern "C" void func_003F47C0(s32, s32);
extern "C" void func_003F47D0(s32, s32);
extern "C" void func_003F47E0(s32, s32);
extern "C" void func_003F47F0(s32, s32);
extern "C" s32 func_003F4800(s32, s32);
extern "C" s32 func_003F4700(s32 p0, s32 p1) {
    s32 r0 = func_000FD9C0(p1, 2);
    func_003F47C0(p0, r0);
    s32 r2 = func_000FD9C0(p1, 1);
    func_003F47D0(p0, r2);
    s32 r4 = func_000FD9C0(p1, 0);
    s32 r5 = func_000FD9C0(r4, 0);
    func_003F47E0(p0, r5);
    s32 r7 = func_000FD9C0(p1, 0);
    s32 r8 = func_000FD9C0(r7, 1);
    func_003F47F0(p0, r8);
    s32 r10 = func_000FD9C0(p1, 3);
    s32 r11 = func_003F4800(p0, r10);
    return r11;
}
