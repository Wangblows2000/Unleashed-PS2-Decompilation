// func_003268B0 (SLUS_218.46, 124 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872F94;
extern "C" void func_00327B20(void*, s32);
extern "C" u8* func_00109540(void*, s32);
struct W15V003268B0_2 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32); };
struct W15V003268B0_4 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32); };
extern "C" void func_003268B0(u8* p0) {
    func_00327B20(p0, 0);
    u8* r1 = func_00109540(p0, 0);
    ((W15V003268B0_2*)r1)->v3(D_00872F94);
    u8* r3 = func_00109540(p0, 1);
    ((W15V003268B0_4*)r3)->v3(D_00872F94);
    *(u8*)(p0 + 0x202) = 0;
    *(u32*)(p0 + 0x208) = 0;
    *(u8*)(p0 + 0x201) = (*(u8*)(p0 + 0x201) + 1);
}
