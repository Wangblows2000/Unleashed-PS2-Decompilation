// func_0028FBF0 (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0028FC40(void*);
extern "C" void func_0029E480(void*, s32);
extern "C" void func_0028FBF0(u8* p0, s32 p1) {
    func_0028FC40(p0);
    func_0029E480(p0 + 0x10, p1);
    *(u32*)(p0 + 0x8) = (*(u32*)((*(u8**)(p0 + 0x10)) + 0x4) + -1);
}
