#include "common.h"
extern f32 D_00870184;
extern "C" void* func_001C57E0();
extern "C" void func_001D74E0(void* p, f32* a, f32* b);
extern "C" void func_0015F810(void* p, s32 x, s32 y, f32 f);
extern "C" void func_0015F870(void* p, s32 x, s32 y, f32 f);
extern "C" void func_001C3A00(void* self, void* p, s32 mode) {
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 e;
    f32 g;
    switch (mode) {
    case 0:
        a = 0.1f;
        c = 5.5f;
        b = 11.1f;
        d = 22.2f;
        e = 33.3f;
        g = 44.0f;
        break;
    case 1:
        a = 0.1f;
        c = 2.5f;
        b = 4.1f;
        e = 14.0f;
        d = 10.2f;
        g = 18.0f;
        break;
    case 2:
        a = 0.01f;
        c = 0.02f;
        d = 0.04f;
        b = 0.03f;
        e = 0.05f;
        g = 40.0f;
        break;
    }
    func_001D74E0(func_001C57E0(), &a, &b);
    func_0015F810(p, 0, 1, a);
    func_0015F870(p, 1, 0, a * D_00870184);
    func_0015F810(p, 1, 0x57, c);
    func_0015F870(p, 0x57, 1, c * D_00870184);
    func_0015F810(p, 0x57, 0x58, b);
    func_0015F870(p, 0x58, 0x57, b * D_00870184);
    func_0015F810(p, 0x58, 0x5B, d);
    func_0015F870(p, 0x5B, 0x58, d * D_00870184);
    func_0015F810(p, 0x5B, 0x5E, e);
    func_0015F870(p, 0x5E, 0x5B, e * D_00870184);
    func_0015F810(p, 0x5E, 0x61, g);
    func_0015F870(p, 0x61, 0x5E, g * D_00870184);
}
