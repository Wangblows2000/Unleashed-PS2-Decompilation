// func_00910120 (PS2ROOT/BIN/ENM_NIGH.BIN, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00978F58[];
extern "C" void func_001F7BD0(s32, s32, s32);
extern "C" s32 func_009122B0(s32, void*);
extern "C" s32 func_00910120(s32 p0) {
    func_001F7BD0(p0, 2, 0x10003E8);
    s32 r1 = func_009122B0(p0, D_00978F58);
    return r1;
}
