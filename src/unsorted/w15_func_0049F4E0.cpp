// func_0049F4E0 (SLUS_218.46, 168 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872688;
extern "C" void func_000DCC90(void*, s32);
extern "C" void func_0016E760(void*, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" void func_001856D0(void*, s32);
extern "C" void func_00183660(void*);
extern "C" void func_0016E200(void*, s32);
extern "C" void func_0016E210(void*, s32);
extern "C" void func_0016E220(void*, s32);
extern "C" void func_0016DF60(void*, s32);
extern "C" void func_004A03F0(void*, s32);
extern "C" void func_004A0400(void*, s32);
extern "C" void func_0049F4E0(u8* p0) {
    u32 l20[4];
    func_000DCC90((u8*)&l20, D_00872688);
    func_0016E760(p0, (u8*)&l20);
    func_000D2760((u8*)&l20, -1);
    func_001856D0(p0, 0x43);
    func_00183660(p0);
    func_0016E200(p0, 0);
    func_0016E210(p0, 0);
    func_0016E220(p0, 0);
    func_0016DF60(p0, 0);
    *(u32*)(p0 + 0x12CC) = 0;
    func_004A03F0(p0, 1);
    func_004A0400(p0, 1);
    *(u8*)(p0 + 0x12C2) = 0;
}
