// EnmReckLess_CStateReleased_vfunc06_ENM_NIGH (PS2ROOT/BIN/ENM_NIGH.BIN, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_00164070(s32);
extern "C" void func_0095F0F0(void*, s32);
extern "C" void func_0095F2E0(void*, s32);
extern "C" void EnmReckLess_CStateReleased_vfunc06_ENM_NIGH(s32 p0) {
    u8* r0 = func_00164070(p0);
    func_0095F0F0(r0, 0);
    func_0095F2E0(r0, 0);
    *(u32*)(r0 + 0xA44) = 0;
}
