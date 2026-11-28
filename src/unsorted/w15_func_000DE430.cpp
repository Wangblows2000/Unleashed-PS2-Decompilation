// func_000DE430 (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00528130(s32);
extern "C" void func_00527EB0(s32);
extern "C" void func_00527F50(s32, s32, s32, s32);
extern "C" void func_005041A0();
extern "C" s32 func_000DE430() {
    func_00528130(2);
    func_00527EB0(1);
    func_00527F50(0, 1, 0, 0);
    func_005041A0();
    return 5;
}
