// func_003BDFD0 (SLUS_218.46, 104 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_00170A40(s32);
extern "C" void func_002D6320(void*, s32);
extern "C" void func_001856E0(void*, s32);
extern "C" s32 func_00191B50(void*);
extern "C" s32 func_003BDFD0(s32 p0) {
    u8* r0 = func_00170A40(p0);
    func_002D6320(r0 + 0x3FC, 0xC);
    func_001856E0(r0, 5);
    func_001856E0(r0, 0x38);
    func_001856E0(r0, 0x39);
    func_001856E0(r0, 0x3A);
    s32 r6 = func_00191B50(r0);
    return r6;
}
