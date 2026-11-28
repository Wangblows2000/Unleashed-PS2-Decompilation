// func_003F7400 (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00119AD0(s32);
extern "C" void func_00116D20(s32, s32);
extern "C" s32 func_003F7400(u8* p0, s32 p1) {
    func_00119AD0(p1);
    func_00116D20(p1, ((*(u32*)(p0 + 0x94) ^ 0) == 0));
    return 1;
}
