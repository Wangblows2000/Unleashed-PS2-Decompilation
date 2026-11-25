#include "common.h"
struct T { u8 p0[0x1A4]; f32 unk1A4; u8 p1[0x1B0 - 0x1A8]; u8 unk1B0[0x21C - 0x1B0]; void* unk21C; u8 p2[0x258 - 0x220]; f32 unk258; u8 p3[0x290 - 0x25C]; u8 unk290; };
extern "C" void func_009A29A0(T* s, f32 v) {
    s->unk1A4 = v;
    s->unk258 = v;
    s->unk21C = s->unk1B0;
    s->unk290 = 0;
}
