#include "common.h"
struct S { u8 p0[4]; u16 h4; u8 p1[0xA44-6]; u8 uA44[0x34]; u8 uA78[4]; };
extern s32 D_0087F7BC[];
extern void* D_00873940;
extern void* D_00872F48;

extern "C" void func_001F7BD0(S*, s32, s32);
extern "C" void func_00984D60(S*);
extern "C" void func_0098A690(S*);
extern "C" void func_0029BBE0(void*, s32);
extern "C" void func_0029BC70(void*, s32);
extern "C" void func_004CC9C0(void*, void*, s32);
extern "C" void* func_001ED970(void*);
extern "C" void func_003CA780(void*, f32);
extern "C" void func_009863E0(S* s) {
    if (D_0087F7BC[0] != 0) { s->h4 = s->h4 | 1; return; }
    func_001F7BD0(s, 4, 0x1000000 | 0x3E8);
    func_00984D60(s);
    func_0098A690(s);
    func_0029BBE0(s->uA44, 1);
    func_0029BC70(s->uA44, 0xE);
    func_004CC9C0(D_00873940, s->uA78, 1);
    func_003CA780(func_001ED970(D_00872F48), 1.0f);
}
