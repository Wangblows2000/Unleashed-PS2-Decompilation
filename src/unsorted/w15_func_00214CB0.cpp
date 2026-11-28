// func_00214CB0 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001EFA60(void*);
extern "C" void func_00214DA0(void*, void*);
extern "C" void func_001F9E20(void*, void*);
extern "C" s32 func_001FA490(void*, void*);
extern "C" s32 func_00214CB0(u8* p0) {
    u32 l20[16];
    func_001EFA60(p0);
    func_00214DA0(p0, p0 + 0x30);
    func_001F9E20((u8*)&l20, p0 + 0x30);
    s32 r3 = func_001FA490(p0 + 0x70, (u8*)&l20);
    return r3;
}
