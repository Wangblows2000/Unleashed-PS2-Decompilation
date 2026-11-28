// func_000E14F0 (SLUS_218.46, 248 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0067EB10(void*, void*, s32);
extern "C" u8* func_000E14F0(u8* p0, u8* p1) {
    *(u32*)p0 = *(u32*)p1;
    *(u32*)(p0 + 0x4) = *(u32*)(p1 + 0x4);
    *(u32*)(p0 + 0x8) = *(u32*)(p1 + 0x8);
    *(u32*)(p0 + 0xC) = *(u32*)(p1 + 0xC);
    *(u32*)(p0 + 0x10) = *(u32*)(p1 + 0x10);
    func_0067EB10(p0 + 0x14, p1 + 0x14, 0x80);
    func_0067EB10(p0 + 0x94, p1 + 0x94, 8);
    func_0067EB10(p0 + 0x9C, p1 + 0x9C, 8);
    func_0067EB10(p0 + 0xA4, p1 + 0xA4, 8);
    func_0067EB10(p0 + 0xAC, p1 + 0xAC, 8);
    func_0067EB10(p0 + 0xB4, p1 + 0xB4, 8);
    func_0067EB10(p0 + 0xBC, p1 + 0xBC, 8);
    func_0067EB10(p0 + 0xC4, p1 + 0xC4, 0x14);
    func_0067EB10(p0 + 0xD8, p1 + 0xD8, 0x10);
    func_0067EB10(p0 + 0xF8, p1 + 0xF8, 8);
    return p0;
}
