// func_001784F0 (SLUS_218.46, 84 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00164070(void*);
extern "C" void func_00183050(s32, f32);
extern "C" s32 func_001856E0(s32, s32);
extern "C" s32 func_001784F0(u8* p0) {
    s32 r0 = func_00164070(p0);
    func_00183050(r0, *(f32*)(p0 + 0x68));
    func_001856E0(r0, 0x44);
    s32 r3 = func_001856E0(r0, 0x45);
    return r3;
}
