// func_003C53E0 (SLUS_218.46, 160 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872F94;
extern "C" u8* func_001090D0(void*, s32);
extern "C" u8* func_00109540(void*, s32);
extern "C" void func_001099B0(void*, s32, s32);
struct W15V003C53E0_1 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32); };
struct W15V003C53E0_3 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32); };
extern "C" void func_003C53E0(u8* p0) {
    *(u32*)(p0 + 0x20C) = 0;
    *(u32*)(p0 + 0x258) = 0;
    u8* r0 = func_001090D0(p0, 0);
    ((W15V003C53E0_1*)r0)->v3(D_00872F94);
    u8* r2 = func_00109540(p0, 0);
    ((W15V003C53E0_3*)r2)->v3(D_00872F94);
    func_001099B0(p0, 1, 0);
    func_001099B0(p0, 2, 0);
    func_001099B0(p0, 4, 0);
    *(u8*)(p0 + 0x295) = (*(u8*)(p0 + 0x295) + 1);
}
