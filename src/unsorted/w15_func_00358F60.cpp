// func_00358F60 (SLUS_218.46, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_002F39C0(void*);
extern "C" void func_002F3A10(void*, f32, f32, f32);
extern "C" s32 func_002F3A20(void*, f32);
extern "C" s32 func_00358F60(u8* p0) {
    func_002F39C0(p0 + 0x1FC);
    func_002F3A10(p0 + 0x1FC, 5.0f, 1.0f, 1.0f);
    s32 r2 = func_002F3A20(p0 + 0x1FC, *(f32*)(p0 + 0x1B4));
    return r2;
}
