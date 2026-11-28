// func_00360EB0 (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00164070(void*);
extern "C" f32 func_00164080(void*);
extern "C" void func_00360EB0(u8* p0) {
    func_00164070(p0);
    *(f32*)(p0 + 0x70) = *(f32*)(p0 + 0x6C);
    f32 r1 = func_00164080(p0);
    *(f32*)(p0 + 0x6C) = r1;
    *(f32*)(p0 + 0x68) = (*(f32*)(p0 + 0x68) + (r1 - *(f32*)(p0 + 0x70)));
}
