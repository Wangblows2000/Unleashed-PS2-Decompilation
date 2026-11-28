// func_004629A0 (SLUS_218.46, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00463020(s32, s32);
extern "C" void func_00463210(s32, s32);
extern "C" void func_00462E40(s32);
extern "C" void func_004632A0(s32);
extern "C" s32 func_00462FB0(s32);
extern "C" s32 func_004629A0(u8* p0) {
    func_00463020(*(u32*)(p0 + 0x50), 0);
    func_00463210(*(u32*)(p0 + 0x50), 0);
    func_00462E40(*(u32*)(p0 + 0x50));
    func_004632A0(*(u32*)(p0 + 0x50));
    s32 r4 = func_00462FB0(*(u32*)(p0 + 0x50));
    return r4;
}
