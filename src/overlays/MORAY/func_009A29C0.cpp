#include "common.h"
struct O { u8 unk0[0xC0]; u8 unkC0[16]; };
extern u8 D_007C2DE0[];
extern "C" void func_001FA490(void*, const void*);
extern "C" void func_001F9E80(void*, void*);
extern "C" void func_001F9D70(void*, void*);
extern "C" void func_0023B040(void*, s32, void*);
extern "C" void* func_001090D0(void*, s32);
extern "C" void func_002152F0(void*, void*);
extern "C" void func_009A29C0(u8* s) {
    func_001FA490(s + 0xC0, D_007C2DE0);
    func_001F9E80(s + 0xC0, s + 0x230);
    func_001F9D70(s + 0xC0, s + 0x240);
    func_0023B040(s, *(s32*)(s + 0x254), s + 0xC0);
    func_002152F0(func_001090D0(s, 0), s + 0xC0);
}
