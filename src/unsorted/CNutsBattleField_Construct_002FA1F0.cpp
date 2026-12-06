// CNutsBattleField_Construct (SLUS_218.46, 108 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00853D00[];
extern "C" u8 D_0041B9A0[];
extern "C" void func_002A34D0(void*);
extern "C" void func_002FA180(void*);
extern "C" s32 func_000D6BE0(s32);
extern "C" s32 func_00539830(s32, void*, s32, s32, s32);
extern "C" u8* CNutsBattleField_Construct(u8* p0) {
    func_002A34D0(p0);
    *(void**)(p0 + 0x8) = D_00853D00;
    func_002FA180(p0 + 0xC);
    *(u32*)(p0 + 0x48) = 0;
    *(u32*)(p0 + 0x4C) = 0;
    s32 r2 = func_000D6BE0(0x148);
    s32 r3 = func_00539830(r2, D_0041B9A0, 0, 0xC, 0x1A);
    *(u32*)(p0 + 0x50) = r3;
    return p0;
}
/* CNutsBattleField_Construct was func_002FA1F0 (address 0x002FA1F0); evidence: analysis/naming/names.csv */
