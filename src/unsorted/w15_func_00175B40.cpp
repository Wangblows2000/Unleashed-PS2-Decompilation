// func_00175B40 (SLUS_218.46, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" f32 func_00164080(void*);
extern "C" void func_001643D0(s32, f32);
struct W15V00175B40_2 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); };
extern "C" void func_00175B40(u8* p0) {
    u32 t0 = *(u32*)(p0 + 0x5C);
    f32 r0 = func_00164080(p0);
    func_001643D0(t0, r0);
    ((W15V00175B40_2*)*(u8**)(p0 + 0x5C))->v5();
}
