// func_001E5440 (SLUS_218.46, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0067ECC8(void*, s32, s32);
extern "C" s32 func_001856E0(void*, s32);
extern "C" s32 func_001E5440(u8* p0) {
    *(u32*)(p0 + 0x10E8) = 0;
    *(u32*)(p0 + 0x1124) = 0;
    *(u32*)(p0 + 0x10EC) = 0;
    *(u32*)(p0 + 0x111C) = 0;
    func_0067ECC8(p0 + 0x10F4, 0, 0x28);
    *(u32*)(p0 + 0x1120) = 0;
    s32 r1 = func_001856E0(p0, 0x4C);
    return r1;
}
