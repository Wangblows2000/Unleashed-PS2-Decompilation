// EnmSpookyMaster_CStateKamae_vfunc06_ENM_NIGH (PS2ROOT/BIN/ENM_NIGH.BIN, 44 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_00164070(s32);
extern "C" s32 func_002F72F0(void*, s32, void*);
extern "C" s32 EnmSpookyMaster_CStateKamae_vfunc06_ENM_NIGH(s32 p0) {
    u8* r0 = func_00164070(p0);
    s32 r1 = func_002F72F0(r0 + 0xFD0, 0, r0);
    return r1;
}
