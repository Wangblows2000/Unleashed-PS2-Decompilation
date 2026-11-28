// func_0039BCD0 (SLUS_218.46, 176 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00856240[];
extern "C" u8 D_00856258[];
extern "C" void func_000DBD60(void*);
extern "C" void func_0028F880(void*, s32);
extern "C" void func_00440DF0(void*);
extern "C" u8* func_0039BCD0(u8* p0) {
    func_000DBD60(p0);
    func_0028F880(p0 + 0x20, 1);
    *(void**)p0 = D_00856240;
    *(void**)(p0 + 0xE4) = D_00856258;
    *(u32*)(p0 + 0xF0) = 0;
    *(u32*)(p0 + 0xF4) = 0;
    *(u32*)(p0 + 0xF8) = 0;
    *(u32*)(p0 + 0xFC) = 0;
    *(u32*)(p0 + 0x100) = 0;
    *(u32*)(p0 + 0x104) = 0;
    *(u32*)(p0 + 0x108) = 0;
    *(u32*)(p0 + 0x10C) = 0;
    *(u32*)(p0 + 0x110) = 0;
    *(u32*)(p0 + 0x114) = 0;
    *(u32*)(p0 + 0x118) = 0;
    *(u32*)(p0 + 0x11C) = 0;
    *(u32*)(p0 + 0x120) = -1;
    *(u32*)(p0 + 0x124) = 8;
    *(u32*)(p0 + 0x128) = 0;
    *(u32*)(p0 + 0x12C) = 0;
    *(u32*)(p0 + 0x130) = 0;
    *(u32*)(p0 + 0x134) = 0;
    *(u32*)(p0 + 0x13C) = 0;
    func_00440DF0(p0 + 0x140);
    *(u32*)(p0 + 0x124) = 0x80000000;
    return p0;
}
