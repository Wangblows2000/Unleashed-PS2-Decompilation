// func_0014AA30 (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_0013EAD0(s32);
extern "C" s32 func_0067ECC8(s32, s32, s32);
extern "C" s32 func_0014AA30(u8* p0, s32 p1) {
    *(u32*)(p0 + 0x4) = p1;
    s32 r0 = func_0013EAD0(((s32)p1 << 2));
    *(u32*)p0 = r0;
    s32 r1 = func_0067ECC8(r0, 0, ((s32)*(u32*)(p0 + 0x4) << 2));
    return r1;
}
