// EnmTitan_CStateAttack_vfunc06_ENM_NIGH (PS2ROOT/BIN/ENM_NIGH.BIN, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_00164070(s32);
extern "C" f32 func_00913460(void*, f32, f32);
extern "C" void EnmTitan_CStateAttack_vfunc06_ENM_NIGH(s32 p0) {
    u8* r0 = func_00164070(p0);
    *(u32*)(r0 + 0xCF0) = 0;
    *(u32*)(r0 + 0x112C) = 0;
    f32 r1 = func_00913460(r0, *(f32*)(r0 + 0x9F0), *(f32*)(r0 + 0x9F4));
    *(f32*)(r0 + 0x1130) = r1;
}
