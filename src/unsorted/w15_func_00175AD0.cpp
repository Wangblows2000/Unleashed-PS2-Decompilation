// func_00175AD0 (SLUS_218.46, 100 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_00175BB0(void*);
extern "C" void func_001643C0(s32, s32);
extern "C" s32 func_001640B0(void*);
extern "C" void func_001643E0(s32, s32);
struct W15V00175AD0_4 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); };
extern "C" void func_00175AD0(u8* p0) {
    s32 r0 = func_00175BB0(p0);
    func_001643C0(*(u32*)(p0 + 0x5C), r0);
    u32 t3 = *(u32*)(p0 + 0x5C);
    s32 r2 = func_001640B0(p0);
    func_001643E0(t3, r2);
    ((W15V00175AD0_4*)*(u8**)(p0 + 0x5C))->v4();
}
