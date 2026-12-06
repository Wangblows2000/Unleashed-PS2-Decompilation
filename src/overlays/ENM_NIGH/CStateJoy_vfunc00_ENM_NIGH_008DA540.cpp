// CStateJoy_vfunc00_ENM_NIGH (PS2ROOT/BIN/ENM_NIGH.BIN, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_008D1D70(void*, s32, s32);
extern "C" s32 func_008D1AD0(void*, s32);
extern "C" s32 CStateJoy_vfunc00_ENM_NIGH(s32 p0, u8* p1) {
    func_008D1D70(p1, 0x14, 1);
    *(u32*)(p1 + 0xA38) = 0;
    *(u32*)(p1 + 0xCC0) = 0;
    *(u32*)(p1 + 0xCC8) = 0;
    *(u8*)(p1 + 0xA1E) = 0;
    s32 r1 = func_008D1AD0(p1, 0x72AAE);
    return r1;
}
