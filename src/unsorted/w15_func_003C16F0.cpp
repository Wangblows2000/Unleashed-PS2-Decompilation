// func_003C16F0 (SLUS_218.46, 120 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003D82B0(void*, s32);
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_003D82F0(void*, s32);
extern "C" void func_003D84C0(void*, f32);
extern "C" void func_003C18C0(void*, s32);
extern "C" void func_003C16F0(u8* p0) {
    func_003D82B0(p0 + 0x1E8, 3);
    func_003D83D0(p0 + 0x1E8, 0.0f);
    func_003D82F0(p0 + 0x1E8, 0);
    func_003D84C0(p0 + 0x1E8, 1.0f);
    func_003C18C0(p0, 0);
    func_003C18C0(p0, 4);
    *(u8*)(p0 + 0x211) = (*(u8*)(p0 + 0x211) + 1);
}
