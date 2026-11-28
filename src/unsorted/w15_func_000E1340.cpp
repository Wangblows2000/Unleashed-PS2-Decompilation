// func_000E1340 (SLUS_218.46, 188 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_0067EB10(void*, void*, s32);
extern "C" s32 func_000E1340(u8* p0, u8* p1) {
    func_0067EB10(p0 + 0x94, p1 + 0x94, 8);
    func_0067EB10(p0 + 0x9C, p1 + 0x9C, 8);
    func_0067EB10(p0 + 0xA4, p1 + 0xA4, 8);
    func_0067EB10(p0 + 0xAC, p1 + 0xAC, 8);
    func_0067EB10(p0 + 0xB4, p1 + 0xB4, 8);
    func_0067EB10(p0 + 0xBC, p1 + 0xBC, 8);
    func_0067EB10(p0 + 0xC4, p1 + 0xC4, 0x14);
    func_0067EB10(p0 + 0xD8, p1 + 0xD8, 0x10);
    s32 r8 = func_0067EB10(p0 + 0xF8, p1 + 0xF8, 8);
    return r8;
}
