// func_00238EC0 (SLUS_218.46, 48 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001FA490(void*);
extern "C" void func_00238EC0(u8* p0) {
    func_001FA490(p0 + 0x10);
    *(u8*)(p0 + 0x50) = 1;
}
