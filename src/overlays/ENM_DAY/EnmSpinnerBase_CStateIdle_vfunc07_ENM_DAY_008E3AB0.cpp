// EnmSpinnerBase_CStateIdle_vfunc07_ENM_DAY (PS2ROOT/BIN/ENM_DAY.BIN, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00164070(s32);
extern "C" void func_00163EE0(s32);
extern "C" s32 func_008E2E80(s32, s32);
extern "C" s32 EnmSpinnerBase_CStateIdle_vfunc07_ENM_DAY(s32 p0) {
    s32 r0 = func_00164070(p0);
    func_00163EE0(p0);
    s32 r2 = func_008E2E80(r0, 0);
    return r2;
}
