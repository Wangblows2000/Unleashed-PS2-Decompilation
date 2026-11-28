// func_004C46B0 (SLUS_218.46, 52 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_002F39C0(void*);
extern "C" s32 func_002F39E0(void*, void*);
extern "C" s32 func_004C46B0(u8* p0) {
    func_002F39C0(p0 + 0x26C);
    s32 r1 = func_002F39E0(p0 + 0x26C, p0 + 0xC0);
    return r1;
}
