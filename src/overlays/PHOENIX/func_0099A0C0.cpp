#include "common.h"
struct O { u8 unk0[0x20]; u8 unk20[0x4B0]; u8 unk4D0[0x748]; s32 unkC18; u8 pad[0xCF0 - 0xC1C]; s32 unkCF0; u8 pad2[4]; s32 unkCF8; s32 unkCFC; };
extern void* D_008733FC;
extern "C" void func_00389E90(s32, void*);
extern "C" void func_0038A000(s32, void*);
extern "C" s32 func_0010BB70(void*);
extern "C" void func_0038AF20(void*, s32, s32);
extern "C" void func_0099A0C0(O* s) {
    s->unkC18 = 0;
    s32 v = s->unkCFC;
    if (v == 1) func_00389E90(0, s->unk4D0);
    else if (v == 2) func_0038A000(10, s->unk4D0);
    void* g = D_008733FC;
    func_0038AF20(g, 0, func_0010BB70(s->unk20));
    s->unkCF0 = 1;
}
