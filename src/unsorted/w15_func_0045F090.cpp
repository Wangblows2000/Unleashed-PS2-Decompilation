// func_0045F090 (SLUS_218.46, 60 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001FA0A0(void*);
extern "C" s32 func_003D7DB0(void*, s32, void*, void*);
extern "C" s32 func_0045F090(u8* p0) {
    func_001FA0A0(p0 + 0x260);
    s32 r1 = func_003D7DB0(p0 + 0x1B4, *(u32*)(p0 + 0x2A0), p0 + 0x260, p0 + 0xC0);
    return r1;
}
