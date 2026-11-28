#include "common.h"
struct O { u8 u0[0x520]; u8 u520[0x10]; u8 p[0xA18 - 0x530]; s32 uA18[4]; u8 p2[0xA54 - 0xA28]; f32 uA54; f32 uA58; f32 uA5C; u8 p3[0xA6C - 0xA60]; s32 uA6C; };
extern "C" s32 func_00322280(s32);
extern "C" void func_00322870(s32, f32);
extern "C" f32 func_003228E0(s32, void*, f32, f32);
extern "C" void func_00988330(O* s) {
    s32 h = s->uA18[s->uA6C];
    if (func_00322280(h)) {
        if (s->uA58 == 0.0f) {
            func_00322870(h, s->uA5C);
        } else {
            func_00322870(h, 0.0f);
        }
        s->uA54 = func_003228E0(h, s->u520, 100.0f, 1.0f);
        func_00322870(h, s->uA54);
    }
}
