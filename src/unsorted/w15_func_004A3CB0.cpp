// func_004A3CB0 (SLUS_218.46, 132 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00222DC0(void*);
extern "C" void func_000FD090(void*);
extern "C" void func_00216C70(void*);
extern "C" u8* func_004A3CB0(u8* p0) {
    func_00222DC0(p0);
    func_000FD090(p0 + 0x38);
    func_000FD090(p0 + 0x70);
    func_00216C70(p0 + 0x9C);
    *(u32*)(p0 + 0x10) = 0;
    *(u32*)(p0 + 0x14) = 0;
    *(u8*)(p0 + 0x18) = 0;
    *(u32*)(p0 + 0x1C) = 0;
    *(u32*)(p0 + 0x20) = 0;
    *(u32*)(p0 + 0x24) = -1;
    *(u8*)(p0 + 0x28) = 0;
    *(u8*)(p0 + 0x29) = 0;
    *(u8*)(p0 + 0x2A) = 0;
    *(u32*)(p0 + 0x2C) = 0;
    *(u32*)(p0 + 0x30) = 0;
    *(u8*)(p0 + 0x34) = 0;
    *(u32*)(p0 + 0x64) = 0;
    *(u32*)(p0 + 0x68) = -1;
    *(u8*)(p0 + 0x6C) = 0;
    *(u32*)(p0 + 0xB4) = 0;
    return p0;
}
