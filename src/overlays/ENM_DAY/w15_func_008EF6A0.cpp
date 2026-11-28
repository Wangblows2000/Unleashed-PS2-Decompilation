// func_008EF6A0 (PS2ROOT/BIN/ENM_DAY.BIN, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0093BCD8[];
extern "C" void func_008EF820(void*);
extern "C" void func_000D2990(void*, void*, s32, void*, s32);
extern "C" s32 func_008EF8A0(void*);
extern "C" s32 func_008EF6A0(u8* p0) {
    func_008EF820(p0);
    func_000D2990(p0 + 0x598, p0, 2, D_0093BCD8, 0x10003E8);
    s32 r2 = func_008EF8A0(p0);
    return r2;
}
