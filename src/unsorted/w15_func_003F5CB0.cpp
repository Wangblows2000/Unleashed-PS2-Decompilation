// func_003F5CB0 (SLUS_218.46, 308 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003F5E20(void*);
extern "C" void func_00223970(void*, void*);
extern "C" void func_0029F7F0(void*, void*);
extern "C" void func_003F5DF0(void*, void*);
extern "C" void func_002C7F40(void*, void*);
extern "C" void func_0029F720(void*, void*);
extern "C" void func_000ED310(void*, void*);
extern "C" void func_003F5CB0(u8* p0, u8* p1) {
    func_003F5E20(p0);
    func_00223970(p0 + 0x20, p1 + 0x20);
    func_0029F7F0(p0 + 0x30, p1 + 0x30);
    func_003F5DF0(p0 + 0x5C, p1 + 0x5C);
    *(u32*)(p0 + 0x6C) = *(u32*)(p1 + 0x6C);
    func_002C7F40(p0 + 0x70, p1 + 0x70);
    *(u32*)(p0 + 0x88) = *(u32*)(p1 + 0x88);
    *(u8*)(p0 + 0x8C) = *(u8*)(p1 + 0x8C);
    *(u32*)(p0 + 0x90) = *(u32*)(p1 + 0x90);
    *(u32*)(p0 + 0x94) = *(u32*)(p1 + 0x94);
    *(u32*)(p0 + 0x98) = *(u32*)(p1 + 0x98);
    *(u8*)(p0 + 0x9C) = *(u8*)(p1 + 0x9C);
    *(u32*)(p0 + 0xA0) = *(u32*)(p1 + 0xA0);
    *(u32*)(p0 + 0xA4) = *(u32*)(p1 + 0xA4);
    *(u32*)(p0 + 0xA8) = *(u32*)(p1 + 0xA8);
    *(u32*)(p0 + 0xAC) = *(u32*)(p1 + 0xAC);
    *(u32*)(p0 + 0xB0) = *(u32*)(p1 + 0xB0);
    *(u32*)(p0 + 0xB4) = *(u32*)(p1 + 0xB4);
    *(u32*)(p0 + 0xB8) = *(u32*)(p1 + 0xB8);
    *(u32*)(p0 + 0xBC) = *(u32*)(p1 + 0xBC);
    *(u32*)(p0 + 0xC0) = *(u32*)(p1 + 0xC0);
    *(f32*)(p0 + 0xC4) = *(f32*)(p1 + 0xC4);
    *(f32*)(p0 + 0xC8) = *(f32*)(p1 + 0xC8);
    func_0029F720(p0 + 0xCC, p1 + 0xCC);
    func_000ED310(p0 + 0xE0, p1 + 0xE0);
    *(f32*)(p0 + 0xF0) = *(f32*)(p1 + 0xF0);
    *(u8*)(p0 + 0xF4) = *(u8*)(p1 + 0xF4);
    func_0029F720(p0 + 0xF8, p1 + 0xF8);
    *(u32*)(p0 + 0x104) = *(u32*)(p1 + 0x104);
    *(u32*)(p0 + 0x108) = *(u32*)(p1 + 0x108);
}
