// func_003EFD90 (SLUS_218.46, 84 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872F48;
extern "C" s32 func_0010CEE0(s32);
extern "C" s32 func_00364F90();
extern "C" void func_00369F60(s32, s32);
extern "C" s32 func_001EE0A0(s32, s32, s32);
extern "C" s32 func_003EFD90(u8* p0) {
    s32 r0 = func_0010CEE0(*(u16*)(p0 + 0x1E6));
    s32 r1 = func_00364F90();
    func_00369F60(r1, (r0 & 0xFFFF));
    s32 r3 = func_001EE0A0(D_00872F48, 4, *(u16*)(p0 + 0x1E6));
    return r3;
}
