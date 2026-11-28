// func_0031D5F0 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0039CCB0(s32, s32, void*);
extern "C" s32 func_001FA490(s32, void*);
extern "C" s32 func_0031D5F0(s32 p0, u8* p1, s32 p2) {
    func_0039CCB0(p2, *(u32*)p1, p1 + 0x20);
    s32 r1 = func_001FA490(p0, p1 + 0x20);
    return r1;
}
