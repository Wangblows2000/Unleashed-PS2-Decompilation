// func_000D6450 (SLUS_218.46, 48 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872C90;
extern "C" u8 D_00872C98;
extern "C" void func_0067ECC8(void*, s32, s32);
extern "C" void func_000D6450() {
    func_0067ECC8((u8*)&D_00872C90, 0, 8);
    D_00872C98 = 0;
    *(u8*)&D_00872C90 = 0xB;
}
