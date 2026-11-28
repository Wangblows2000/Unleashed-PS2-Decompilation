// func_000F1AC0 (SLUS_218.46, 48 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_008709E0;
extern "C" void func_000F1AF0(void*, void*, void*);
extern "C" u8* func_000F1AC0(u8* p0) {
    func_000F1AF0(p0, p0 + 0x40, (u8*)&D_008709E0);
    return p0;
}
