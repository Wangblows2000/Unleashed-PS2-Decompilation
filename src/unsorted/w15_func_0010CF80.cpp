// func_0010CF80 (SLUS_218.46, 152 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000FD090(void*);
extern "C" void CGameSetting_CNutsMission_Construct(void*);
extern "C" void func_0010D210(void*, s32);
extern "C" void func_0010D4A0(void*, s32);
extern "C" void func_0010D4D0(void*, s32);
extern "C" void func_0010D4E0(void*, s32);
extern "C" void func_0010D640(void*);
extern "C" u8* func_0010CF80(u8* p0) {
    func_000FD090(p0 + 0x2C);
    func_000FD090(p0 + 0x58);
    CGameSetting_CNutsMission_Construct(p0 + 0xD4);
    func_0010D210(p0, 0);
    func_0010D4A0(p0, 0);
    *(u32*)(p0 + 0x10) = 0;
    func_0010D4D0(p0, -1);
    *(u32*)(p0 + 0x20) = -1;
    *(u32*)(p0 + 0x28) = 0;
    func_0010D4E0(p0, 0);
    func_0010D640(p0);
    *(u32*)(p0 + 0xC8) = -1;
    *(u32*)(p0 + 0xC4) = 0;
    *(u8*)(p0 + 0x84) = 0;
    *(u8*)(p0 + 0x85) = 0;
    return p0;
}
