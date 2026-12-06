// EnmBigChaser_CBigChaserParam_Construct_ENM_DAY (PS2ROOT/BIN/ENM_DAY.BIN, 152 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00865500[];
extern "C" u8 D_008621F8[];
extern "C" void func_002A34D0(void*);
extern "C" void func_001F94C0(void*);
extern "C" u8* EnmBigChaser_CBigChaserParam_Construct_ENM_DAY(u8* p0) {
    func_002A34D0(p0);
    *(void**)(p0 + 0x8) = D_00865500;
    *(void**)(p0 + 0x2C) = D_008621F8;
    func_001F94C0(p0 + 0x20);
    *(void**)(p0 + 0x3C) = D_008621F8;
    func_001F94C0(p0 + 0x30);
    *(void**)(p0 + 0x4C) = D_008621F8;
    func_001F94C0(p0 + 0x40);
    *(void**)(p0 + 0x5C) = D_008621F8;
    func_001F94C0(p0 + 0x50);
    *(u32*)(p0 + 0x64) = 0;
    *(u32*)(p0 + 0x68) = 0;
    *(u32*)(p0 + 0x6C) = 0;
    *(u32*)(p0 + 0xC) = 0;
    *(u32*)(p0 + 0x10) = 0;
    return p0;
}
