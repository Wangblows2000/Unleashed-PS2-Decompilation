// func_003F5150 (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007F58B8[];
extern "C" void LoadNcpFilesFromArchive(void*);
extern "C" s32 func_00222FE0(void*, void*);
extern "C" void func_00216E00(void*, s32);
extern "C" s32 func_00217220(void*);
extern "C" s32 func_003F5150(u8* p0) {
    LoadNcpFilesFromArchive(p0 + 0x20);
    s32 r1 = func_00222FE0(p0 + 0x20, D_007F58B8);
    func_00216E00(p0 + 0x70, r1);
    s32 r3 = func_00217220(p0 + 0x70);
    return r3;
}
