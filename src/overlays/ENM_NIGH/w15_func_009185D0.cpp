// EnmTitan_CStateWalk_vfunc04_ENM_NIGH (PS2ROOT/BIN/ENM_NIGH.BIN, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00164070(void*);
extern "C" s32 func_00913110(s32, s32, s32, s32, f32);
extern "C" s32 EnmTitan_CStateWalk_vfunc04_ENM_NIGH(u8* p0) {
    s32 r0 = func_00164070(p0);
    *(u32*)(p0 + 0x5C) = 0;
    *(u32*)(p0 + 0x70) = 0;
    *(u32*)(p0 + 0x74) = 0;
    *(u32*)(p0 + 0x78) = 0;
    s32 r1 = func_00913110(r0, 0xA, 1, 0, 0.2f);
    return r1;
}
