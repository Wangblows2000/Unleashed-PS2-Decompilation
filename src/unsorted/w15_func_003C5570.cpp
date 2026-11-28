// func_003C5570 (SLUS_218.46, 268 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872FBC;
extern "C" void func_003C6130(void*, s32);
extern "C" u8* func_001090D0(void*, s32);
extern "C" s32 func_001FE7A0(void*, s32, s32);
extern "C" s32 func_001FE6E0(void*);
extern "C" s32 func_001FEE70(s32, s32);
extern "C" u8* func_00109540(void*, s32);
extern "C" f32 func_003D8810(void*);
extern "C" void func_003D87F0(void*, f32);
extern "C" void func_003D8750(void*);
extern "C" void func_001099B0(void*, s32, s32);
struct W15V003C5570_5 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32); };
struct W15V003C5570_7 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32); };
extern "C" void func_003C5570(u8* p0) {
    u32 l50[4];
    u32 l40[4];
    func_003C6130(p0, 0);
    u8* r1 = func_001090D0(p0, 0);
    s32 r2 = func_001FE7A0((u8*)&l50, 0xB, 8);
    s32 r3 = func_001FE6E0((u8*)&l40);
    s32 r4 = func_001FEE70(r2, r3);
    ((W15V003C5570_5*)r1)->v3(r4);
    u8* r6 = func_00109540(p0, 0);
    ((W15V003C5570_7*)r6)->v3(D_00872FBC);
    f32 r8 = func_003D8810(p0 + 0x27C);
    func_003D87F0(p0 + 0x27C, r8);
    func_003D8750(p0 + 0x27C);
    *(void**)(p0 + 0x20C) = p0 + 0x1EC;
    *(void**)(p0 + 0x258) = p0 + 0x240;
    func_001099B0(p0, 1, 1);
    func_001099B0(p0, 2, 1);
    func_001099B0(p0, 4, 1);
    *(u8*)(p0 + 0x295) = (*(u8*)(p0 + 0x295) + 1);
}
