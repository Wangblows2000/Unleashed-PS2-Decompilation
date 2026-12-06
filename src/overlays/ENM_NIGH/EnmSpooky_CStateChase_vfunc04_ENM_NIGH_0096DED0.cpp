// EnmSpooky_CStateChase_vfunc04_ENM_NIGH (PS2ROOT/BIN/ENM_NIGH.BIN, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00164070(void*);
extern "C" void func_00969BF0(s32, s32, s32, s32, f32);
extern "C" void EnmSpooky_CStateChase_vfunc04_ENM_NIGH(u8* p0) {
    s32 r0 = func_00164070(p0);
    func_00969BF0(r0, 0x1B, 1, 0, 0.2f);
    *(u32*)(p0 + 0x60) = 0;
    *(u32*)(p0 + 0x64) = 0;
    *(u32*)(p0 + 0x5C) = 0;
    *(u32*)(p0 + 0x68) = 0;
}
