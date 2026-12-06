// EnmAirChaserMissile_vfunc05_ENM_DAY (PS2ROOT/BIN/ENM_DAY.BIN, 92 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000D9530(void*);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_001FA090(void*, f32, f32, f32);
extern "C" s32 func_000D9580(void*, void*, s32, s32);
extern "C" s32 EnmAirChaserMissile_vfunc05_ENM_DAY(u8* p0) {
    u32 l20[16];
    func_000D9530(p0 + 0x4B0);
    func_001FA490((u8*)&l20, p0 + 0x4D0);
    func_001FA090((u8*)&l20, *(f32*)(p0 + 0x614), *(f32*)(p0 + 0x614), *(f32*)(p0 + 0x614));
    s32 r3 = func_000D9580((u8*)&l20, p0 + 0x370, 0x80000000, 0);
    return r3;
}
