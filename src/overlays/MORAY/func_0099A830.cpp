#include "common.h"
struct O { u8 unk0[4]; u16 unk4; u8 pad[0xC0 - 6]; u8 unkC0[0xF0]; u8 unk1B0[0x10]; u8 unk1C0[0x10]; };
extern u8 D_007C2DE0[];
extern "C" void func_001FA490(void*, const void*);
extern "C" void func_001F9E80(void*, void*);
extern "C" void func_001F9D70(void*, void*);
extern "C" void func_001FA0D0(void*, f32, f32, f32);
extern "C" void* func_001090D0(O*, s32);
extern "C" void func_002152F0(void*, void*);
extern "C" void func_0099A830(O* s) {
    if (!(s->unk4 & 1)) {
        u8 tmp[0x40];
        func_001FA490(s->unkC0, D_007C2DE0);
        func_001F9E80(s->unkC0, s->unk1B0);
        func_001F9D70(s->unkC0, s->unk1C0);
        func_001FA490(tmp, s->unkC0);
        func_001FA0D0(tmp, 0.0f, 0.5f, 0.0f);
        func_002152F0(func_001090D0(s, 0), tmp);
    }
}
