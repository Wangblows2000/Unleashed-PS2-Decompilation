// func_0027D0E0 (SLUS_218.46, 84 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0017D800(void*, void*);
extern "C" s32 func_0027D290(void*);
extern "C" s32 func_0027D0E0(u8* p0, u8* p1) {
    *(u8*)(p0 + 0x24) = 0;
    *(u8*)(p0 + 0x25) = 1;
    *(u8*)(p0 + 0x26) = 0;
    *(u8*)(p0 + 0x27) = 0;
    *(u8*)(p0 + 0x28) = 0;
    *(f32*)(p0 + 0x34) = *(f32*)p1;
    func_0017D800(p0 + 0x38, p1 + 0x4);
    s32 r1 = func_0027D290(p0);
    return r1;
}
