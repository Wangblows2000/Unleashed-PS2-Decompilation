// CStateOrder_vfunc02_ENM_NIGH (PS2ROOT/BIN/ENM_NIGH.BIN, 52 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0059AC00(s32, f32);
extern "C" void CStateOrder_vfunc02_ENM_NIGH(s32 p0, u8* p1) {
    func_0059AC00(*(u32*)(p1 + 0xFB8), 1.0f);
    *(u32*)(p1 + 0xA5C) = 0;
}
