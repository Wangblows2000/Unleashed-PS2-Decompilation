// func_00287EE0 (SLUS_218.46, 128 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* CsdmScene_GetOrCreateMotionPattern();
extern "C" void func_00287EE0(f32 f0, f32 f1) {
    u8* r0 = CsdmScene_GetOrCreateMotionPattern();
    *(f32*)((*(u8**)(r0 + 0xC)) + 0x38) = f0;
    *(f32*)((*(u8**)(r0 + 0xC)) + 0x3C) = f1;
    *(u32*)((*(u8**)(r0 + 0xC)) + 0x7C) = (*(u32*)((*(u8**)(r0 + 0xC)) + 0x7C) & -0x11);
    *(u32*)((*(u8**)(r0 + 0xC)) + 0x7C) = (*(u32*)((*(u8**)(r0 + 0xC)) + 0x7C) & -0x21);
    *(u32*)((*(u8**)(r0 + 0xC)) + 0x7C) = (*(u32*)((*(u8**)(r0 + 0xC)) + 0x7C) & 0xFFF7FFFF);
}
