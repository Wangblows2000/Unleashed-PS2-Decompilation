// func_003E88A0 (SLUS_218.46, 92 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007F4FF8[];
extern "C" void LoadNcpFilesFromArchive(s32);
extern "C" s32 func_00222FE0(s32, void*);
extern "C" void func_00216E00(void*, s32);
extern "C" void func_00216F00(void*);
extern "C" void func_00217140(void*);
extern "C" s32 func_00217220(void*);
extern "C" s32 func_003E88A0(u8* p0) {
    LoadNcpFilesFromArchive(*(u32*)(p0 + 0xC));
    s32 r1 = func_00222FE0(*(u32*)(p0 + 0xC), D_007F4FF8);
    func_00216E00(p0 + 0x3EC, r1);
    func_00216F00(p0 + 0x3EC);
    func_00217140(p0 + 0x3EC);
    s32 r5 = func_00217220(p0 + 0x3EC);
    return r5;
}
