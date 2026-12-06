// func_004506B0 (SLUS_218.46, 108 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007FB4A8[];
extern "C" u8 D_007FB7C0[];
extern "C" void LoadNcpFilesFromArchive(void*);
extern "C" s32 func_00222FE0(void*, void*);
extern "C" void func_00216E00(void*, s32);
extern "C" void func_00216F00(void*);
extern "C" void func_00217140(void*);
extern "C" void func_00217220(void*);
extern "C" s32 BasicString_AssignCStr(void*, void*);
extern "C" s32 func_004506B0(u8* p0) {
    LoadNcpFilesFromArchive(p0 + 0x20);
    s32 r1 = func_00222FE0(p0 + 0x20, D_007FB4A8);
    func_00216E00(p0 + 0xD4, r1);
    func_00216F00(p0 + 0xD4);
    func_00217140(p0 + 0xD4);
    func_00217220(p0 + 0xD4);
    s32 r6 = BasicString_AssignCStr(p0 + 0xEC, D_007FB7C0);
    return r6;
}
