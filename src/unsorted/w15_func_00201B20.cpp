// func_00201B20 (SLUS_218.46, 88 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084F690[];
extern "C" u8 D_007C3310[];
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_00201C20(void*);
extern "C" u8* func_00201B20(u8* p0, s32 p1) {
    *(void**)p0 = D_0084F690;
    func_000DCC90(p0 + 0x8, D_007C3310);
    *(u32*)(p0 + 0x1C) = p1;
    func_00201C20(p0);
    return p0;
}
