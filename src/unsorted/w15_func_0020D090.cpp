// func_0020D090 (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00170A40(s32);
extern "C" void func_001856E0(s32, s32);
extern "C" s32 func_0018B310(s32);
extern "C" s32 func_0020D090(s32 p0) {
    s32 r0 = func_00170A40(p0);
    func_001856E0(r0, 5);
    func_001856E0(r0, 0x1D);
    s32 r3 = func_0018B310(r0);
    return r3;
}
