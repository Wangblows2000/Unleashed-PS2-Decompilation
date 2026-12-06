// func_00407E50 (SLUS_218.46, 172 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003F5E20(void*);
extern "C" void func_0029F7F0(void*, void*);
extern "C" void func_00407FA0(void*, void*);
extern "C" void func_00407F20(void*, void*);
extern "C" void func_00407F00(void*, void*);
extern "C" void func_000DB420(void*, void*, void*);
extern "C" void CVector_Destruct(void*, s32);
extern "C" void func_00407E50(u8* p0, u8* p1) {
    u32 l30[4];
    func_003F5E20(p0);
    func_0029F7F0(p0 + 0x20, p1 + 0x20);
    *(u8*)(p0 + 0x4C) = *(u8*)(p1 + 0x4C);
    func_00407FA0(p0 + 0x50, p1 + 0x50);
    func_00407F20(p0 + 0x230, p1 + 0x230);
    *(u32*)(p0 + 0x258) = *(u32*)(p1 + 0x258);
    *(u32*)(p0 + 0x25C) = *(u32*)(p1 + 0x25C);
    func_00407F00(p0 + 0x260, p1 + 0x260);
    func_000DB420((u8*)&l30, p0 + 0x270, p1 + 0x270);
    CVector_Destruct((u8*)&l30, -1);
    *(u8*)(p0 + 0x280) = *(u8*)(p1 + 0x280);
    *(u8*)(p0 + 0x281) = *(u8*)(p1 + 0x281);
    *(f32*)(p0 + 0x284) = *(f32*)(p1 + 0x284);
}
