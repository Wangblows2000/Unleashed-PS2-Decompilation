// CVector_Construct3_ENM_NIGH (PS2ROOT/BIN/ENM_NIGH.BIN, 156 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00866548[];
extern "C" u8 D_007C2DD0[];
extern "C" u8 D_007C2DE0[];
extern "C" void func_001F9760(void*, void*);
extern "C" void func_001FA490(void*, void*);
extern "C" u8* CVector_Construct3_ENM_NIGH(u8* p0) {
    *(u8*)p0 = 0;
    *(u8*)(p0 + 0x1) = 0;
    *(u32*)(p0 + 0x4) = 0;
    *(u32*)(p0 + 0x8) = 0;
    *(void**)(p0 + 0x1C) = D_00866548;
    func_001F9760(p0 + 0x10, D_007C2DD0);
    *(void**)(p0 + 0x2C) = D_00866548;
    func_001F9760(p0 + 0x20, D_007C2DD0);
    *(void**)(p0 + 0x3C) = D_00866548;
    func_001F9760(p0 + 0x30, D_007C2DD0);
    *(u32*)(p0 + 0x40) = 0;
    func_001FA490(p0 + 0x50, D_007C2DE0);
    return p0;
}
