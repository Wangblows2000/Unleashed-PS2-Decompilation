// func_008DAAA0 (PS2ROOT/BIN/ENM_DAY.BIN, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_002C5D30(s32, void*, s32, s32, f32);
extern "C" void func_008DAAA0(u8* p0) {
    func_002C5D30(0x32CAE, p0 + 0x520, 0, 0, 500.0f);
    *(u16*)(p0 + 0x4) = (*(u16*)(p0 + 0x4) | 0x1);
}
