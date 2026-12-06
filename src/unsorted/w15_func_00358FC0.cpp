// func_00358FC0 (SLUS_218.46, 116 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00358B80(void*);
extern "C" s32 func_001090D0(void*, s32);
extern "C" void func_002152F0(s32, void*);
extern "C" s32 func_00109540(void*, s32);
extern "C" void func_001FE260(s32, void*);
extern "C" void GimEvilPendulum_SendDamageToPlayer(void*);
extern "C" void func_00359560(void*, void*);
extern "C" s32 func_002F39E0(void*, void*);
extern "C" s32 func_00358FC0(u8* p0) {
    u32 l20[16];
    func_00358B80(p0);
    s32 r1 = func_001090D0(p0, 0);
    func_002152F0(r1, p0 + 0xC0);
    s32 r3 = func_00109540(p0, 0);
    func_001FE260(r3, p0 + 0xC0);
    GimEvilPendulum_SendDamageToPlayer(p0);
    func_00359560((u8*)&l20, p0);
    s32 r7 = func_002F39E0(p0 + 0x1FC, (u8*)&l20);
    return r7;
}
