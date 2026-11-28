// func_00533280 (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00873EE8;
extern "C" u8 D_00873EE9;
extern "C" u8 D_00873EEA;
extern "C" u8 D_00873EEB;
extern "C" void func_00533280(s32 p0) {
    D_00873EE8 = ((u32)((p0 & 0xFF000000) + 1) >> 25);
    D_00873EE9 = ((u32)((p0 & 0xFF0000) + 1) >> 17);
    D_00873EEA = ((u32)((p0 & 0xFF00) + 1) >> 9);
    D_00873EEB = ((u32)((p0 & 0xFF) + 1) >> 1);
}
