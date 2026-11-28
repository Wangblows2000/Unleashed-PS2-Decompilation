// func_003B2060 (SLUS_218.46, 216 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007F0C78[];
extern "C" u8 D_007F0C88[];
extern "C" u8 D_007F0C98[];
extern "C" u8 D_007F0CA8[];
extern "C" u8 D_007F0FF8[];
extern "C" u8 D_007F0FE8[];
extern "C" s32 func_00218350(void*, void*, s32);
extern "C" void func_002178B0(void*, void*);
extern "C" s32 func_003B2060(u8* p0) {
    func_00218350(p0 + 0x1C4, D_007F0C78, 0);
    func_00218350(p0 + 0x1C4, D_007F0C88, 0);
    func_00218350(p0 + 0x1C4, D_007F0C98, 0);
    func_00218350(p0 + 0x1C4, D_007F0CA8, 0);
    func_002178B0(p0 + 0x1C4, D_007F0C78);
    func_002178B0(p0 + 0x1C4, D_007F0C88);
    func_002178B0(p0 + 0x1C4, D_007F0C98);
    func_002178B0(p0 + 0x1C4, D_007F0CA8);
    func_00218350(p0 + 0x1C4, D_007F0FF8, 0);
    s32 r9 = func_00218350(p0 + 0x1C4, D_007F0FE8, 0);
    return r9;
}
