// func_000F1E10 (SLUS_218.46, 52 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000F1E60(s32);
extern "C" void func_000F1E50(s32, s32);
extern "C" s32 func_000F1E10(s32 p0) {
    func_000F1E60(p0);
    func_000F1E50(p0, 0);
    return p0;
}
