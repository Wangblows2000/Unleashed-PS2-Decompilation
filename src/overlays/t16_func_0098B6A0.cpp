#include "common.h"
extern "C" u32 func_00680488();
extern "C" void func_0098E5D0(void* s, s32 a, s32 b, s32 c, f32 d);
struct T16OB6A0 { u8 pad[0xA60]; f32 ua60; f32 ua64; f32 ua68; u8 pad2[0xBB0 - 0xA6C]; u32 ubb0; s32 ubb4; f32 ubb8; s32 ubbc; s32 ubc0; s32 ubc4; s32 ubc8; s32 ubcc; };
extern "C" void func_0098B6A0(T16OB6A0* s) {
    s->ubb8 = 0.0f;
    s->ubc0 = 0;
    s->ubc4 = 0;
    s->ubc8 = 0;
    s->ubcc = 0;
    s32 tbl[2] = { 0xD, 0xC };
    s->ubb0 = (func_00680488() & 7) >> 2;
    if (s->ubb0 == 1) {
        if (s->ua60 <= s->ua68) s->ubb0 = 0;
    } else if (s->ubb0 == 0) {
        if (s->ua60 >= s->ua64) s->ubb0 = 1;
    }
    func_0098E5D0(s, tbl[s->ubb0], 1, 0, 1.0f);
    s->ubb4 = 1;
    s->ubb8 = (f32)((s32)func_00680488() % 5);
    s->ubc4 = 0;
}
