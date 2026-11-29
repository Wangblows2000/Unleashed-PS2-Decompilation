#include "common.h"
extern "C" u32 func_00680488();
extern "C" void func_0098E5D0(void* s, s32 a, s32 b, s32 c, f32 d);
struct T16OACA0 { u8 pad[0xA88]; u32 ua88; u8 pad2[0xBB0 - 0xA8C]; u32 ubb0; s32 ubb4; f32 ubb8; u8 pad3[0xC]; s32 ubc8; };
extern "C" void func_0098ACA0(T16OACA0* s) {
    s32 tbl[2] = { 0x1C, 0x1B };
    if (s->ua88 - 2 < 2) {
        s->ubb0 = 0;
    } else {
        s->ubb0 = (func_00680488() & 7) >> 2;
    }
    func_0098E5D0(s, tbl[s->ubb0], 1, 0, 1.0f);
    s->ubb4 = 1;
    s->ubb8 = (f32)((s32)func_00680488() % 5);
    s->ubc8 = 0;
}
