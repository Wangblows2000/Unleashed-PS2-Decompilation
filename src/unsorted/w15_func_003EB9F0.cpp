// func_003EB9F0 (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003EBA40(void*);
extern "C" void func_003EB9F0(u8* p0, f32 f0, f32 f1) {
    func_003EBA40(p0);
    *(f32*)(p0 + 0x8) = f0;
    *(f32*)(p0 + 0xC) = f1;
}
