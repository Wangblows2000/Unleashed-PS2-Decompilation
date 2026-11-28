// func_003C5770 (SLUS_218.46, 220 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872FBC;
extern "C" u8* func_001090D0(void*, s32);
extern "C" s32 func_001FE7A0(void*, s32, s32);
extern "C" s32 func_001FE6E0(void*);
extern "C" s32 func_001FEE70(s32, s32);
extern "C" u8* func_00109540(void*, s32);
extern "C" void func_001099B0(void*, s32, s32);
struct W15V003C5770_4 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32); };
struct W15V003C5770_6 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32); };
extern "C" void func_003C5770(u8* p0) {
    u32 l50[4];
    u32 l40[4];
    *(u32*)(p0 + 0x20C) = 0;
    *(u32*)(p0 + 0x258) = 0;
    u8* r0 = func_001090D0(p0, 0);
    s32 r1 = func_001FE7A0((u8*)&l50, 0xB, 8);
    s32 r2 = func_001FE6E0((u8*)&l40);
    s32 r3 = func_001FEE70(r1, r2);
    ((W15V003C5770_4*)r0)->v3(r3);
    u8* r5 = func_00109540(p0, 0);
    ((W15V003C5770_6*)r5)->v3(D_00872FBC);
    func_001099B0(p0, 1, 1);
    func_001099B0(p0, 2, 1);
    func_001099B0(p0, 4, 0);
    *(u8*)(p0 + 0x295) = (*(u8*)(p0 + 0x295) + 1);
}
