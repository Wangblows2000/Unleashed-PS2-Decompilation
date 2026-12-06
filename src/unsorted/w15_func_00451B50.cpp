// func_00451B50 (SLUS_218.46, 148 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007FB870[];
extern "C" void LoadNcpFilesFromArchive(s32, s32);
extern "C" s32 func_00222FE0(s32, void*);
extern "C" void func_00216E00(s32, s32);
extern "C" void func_000FD190(s32);
extern "C" void func_00216F00(s32);
extern "C" void func_00217140(s32);
extern "C" void func_00217220(s32);
extern "C" s32 func_00451BF0(s32);
extern "C" s32 func_00451B50(u8* p0) {
    u32 t0 = *(u32*)(p0 + 0x4);
    LoadNcpFilesFromArchive((t0 + 340), (t0 + 48));
    s32 r1 = func_00222FE0((t0 + 340), D_007FB870);
    u32 t3 = *(u32*)(p0 + 0x4);
    func_00216E00((t3 + 292), r1);
    u32 t5 = *(u32*)(p0 + 0x4);
    func_000FD190((t5 + 48));
    u32 t7 = *(u32*)(p0 + 0x4);
    func_00216F00((t7 + 292));
    u32 t9 = *(u32*)(p0 + 0x4);
    func_00217140((t9 + 292));
    u32 t11 = *(u32*)(p0 + 0x4);
    func_00217220((t11 + 292));
    u32 t13 = *(u32*)(p0 + 0x4);
    s32 r7 = func_00451BF0(t13);
    return r7;
}
