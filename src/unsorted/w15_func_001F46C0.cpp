// func_001F46C0 (SLUS_218.46, 56 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084F410[];
extern "C" void func_0011AB60(void*);
extern "C" u8* func_001F46C0(u8* p0) {
    *(void**)p0 = D_0084F410;
    func_0011AB60(p0 + 0x4);
    return p0;
}
