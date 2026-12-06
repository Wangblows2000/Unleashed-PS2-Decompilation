// CVector_Construct_GAIA_2ND (PS2ROOT/BIN/GAIA_2ND.BIN, 208 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0086F090[];
extern "C" void func_001F94C0(void*);
extern "C" u8* CVector_Construct_GAIA_2ND(u8* p0) {
    *(u32*)p0 = 0;
    *(u32*)(p0 + 0x8) = -1;
    *(void**)(p0 + 0x1C) = D_0086F090;
    func_001F94C0(p0 + 0x10);
    *(void**)(p0 + 0x2C) = D_0086F090;
    func_001F94C0(p0 + 0x20);
    *(void**)(p0 + 0x3C) = D_0086F090;
    func_001F94C0(p0 + 0x30);
    *(void**)(p0 + 0x4C) = D_0086F090;
    func_001F94C0(p0 + 0x40);
    *(void**)(p0 + 0x5C) = D_0086F090;
    func_001F94C0(p0 + 0x50);
    *(void**)(p0 + 0x6C) = D_0086F090;
    func_001F94C0(p0 + 0x60);
    *(void**)(p0 + 0x7C) = D_0086F090;
    func_001F94C0(p0 + 0x70);
    *(void**)(p0 + 0x8C) = D_0086F090;
    func_001F94C0(p0 + 0x80);
    return p0;
}
