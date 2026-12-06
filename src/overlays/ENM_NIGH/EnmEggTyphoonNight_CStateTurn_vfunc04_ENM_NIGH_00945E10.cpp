// EnmEggTyphoonNight_CStateTurn_vfunc04_ENM_NIGH (PS2ROOT/BIN/ENM_NIGH.BIN, 100 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_00164070(void*);
extern "C" void func_009431F0(void*, s32, s32, s32, s32, f32);
extern "C" s32 func_00943280(void*, s32, s32, s32);
extern "C" void EnmEggTyphoonNight_CStateTurn_vfunc04_ENM_NIGH(u8* p0) {
    u8* r0 = func_00164070(p0);
    *(u32*)(p0 + 0x5C) = 0;
    func_009431F0(r0, 0x17, 1, 0, 0, 0.2f);
    s32 r2 = func_00943280(r0, 0x3EAE, 0, -1);
    *(u32*)(r0 + 0xC80) = r2;
    *(u32*)(r0 + 0xC34) = 0;
}
