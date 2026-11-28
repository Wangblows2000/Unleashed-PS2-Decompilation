// func_00257450 (SLUS_218.46, 52 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00257490(void*);
extern "C" void func_002395E0(void*);
extern "C" s32 func_00257530(void*);
extern "C" s32 func_00257450(u8* p0) {
    func_00257490(p0);
    func_002395E0(p0 + 0x1C);
    s32 r2 = func_00257530(p0);
    return r2;
}
