// func_00175A00 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00175B90(s32);
extern "C" s32 func_00175BB0(s32);
extern "C" s32 func_001856E0(s32, s32);
extern "C" s32 func_00175A00(s32 p0) {
    func_00175B90(p0);
    s32 r1 = func_00175BB0(p0);
    func_001856E0(r1, 0x11);
    s32 r3 = func_001856E0(r1, 5);
    return r3;
}
