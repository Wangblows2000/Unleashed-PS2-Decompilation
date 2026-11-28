// func_003EFCE0 (SLUS_218.46, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872F48;
extern "C" s32 func_003F0050(void*);
extern "C" void func_004201B0(s32, s32, s32);
extern "C" void func_001EE0A0(s32, s32, s32);
extern "C" s32 func_001EE030(s32, s32);
extern "C" s32 func_003EFCE0(u8* p0) {
    s32 r0 = func_003F0050(p0);
    func_004201B0(r0, *(u16*)(p0 + 0x1E6), 1);
    func_001EE0A0(D_00872F48, 3, *(u16*)(p0 + 0x1E6));
    s32 r3 = func_001EE030(D_00872F48, 1);
    return r3;
}
