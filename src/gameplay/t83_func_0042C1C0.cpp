#include "common.h"
struct Vtx42C1C0 { f32 x, y; u32 c; };
struct S42C1C0 { f32 alpha; u32 color; };
extern "C" void func_00528130(s32 a);
extern "C" void func_00527EB0(s32 a);
extern "C" void func_00525660(s32 a);
extern "C" void func_00525760(s32 a, s32 b);
extern "C" void func_00525A30(s32 a, Vtx42C1C0* v, s32 n, f32 z);
extern "C" void func_00525EC0(void);
extern "C" void func_0042C1C0(S42C1C0* s) {
    if (s->alpha == 0.0f) return;
    u32 col = (s->color & 0xFFFFFF00) | (s32)(255.0f * s->alpha);
    f32 pos[4][2] = { { 0.0f, 0.0f }, { 640.0f, 0.0f }, { 0.0f, 480.0f }, { 640.0f, 480.0f } };
    Vtx42C1C0 v[4];
    for (int i = 0; i < 4; i++) {
        v[i].x = pos[i][0];
        v[i].y = pos[i][1];
        v[i].c = col;
    }
    func_00528130(1);
    func_00527EB0(0);
    func_00525660(1);
    func_00525760(1, 1);
    func_00525A30(1, v, 4, -1.0f);
    func_00525EC0();
    func_00528130(2);
    func_00527EB0(1);
}
