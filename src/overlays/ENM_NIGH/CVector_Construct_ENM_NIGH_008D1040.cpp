// CVector_Construct_ENM_NIGH (PS2ROOT/BIN/ENM_NIGH.BIN, 80 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00866548[];
extern "C" void func_001F94C0(void*);
extern "C" u8* CVector_Construct_ENM_NIGH(u8* p0) {
    *(void**)(p0 + 0x1C) = D_00866548;
    func_001F94C0(p0 + 0x10);
    *(u32*)p0 = 0;
    *(u32*)(p0 + 0x4) = 1;
    *(u32*)(p0 + 0x10) = 0;
    *(u32*)(p0 + 0x14) = 0;
    *(u32*)(p0 + 0x18) = 0;
    return p0;
}
