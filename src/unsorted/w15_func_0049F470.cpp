// func_0049F470 (SLUS_218.46, 104 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0049E440(void*);
extern "C" void func_001E2C20(void*);
extern "C" void func_001856D0(void*, s32);
extern "C" void func_004A03F0(void*, s32);
extern "C" void func_004A0400(void*, s32);
extern "C" void func_0049F470(u8* p0) {
    func_0049E440(p0);
    func_001E2C20(p0);
    func_001856D0(p0, 0x43);
    *(u8*)(p0 + 0x12C1) = 0;
    *(u8*)(p0 + 0x1418) = 0;
    *(u32*)(p0 + 0x141C) = 0;
    *(u32*)(p0 + 0x14D4) = 0;
    *(u32*)(p0 + 0x12CC) = 0;
    func_004A03F0(p0, 1);
    func_004A0400(p0, 1);
    *(u8*)(p0 + 0x12C2) = 0;
}
