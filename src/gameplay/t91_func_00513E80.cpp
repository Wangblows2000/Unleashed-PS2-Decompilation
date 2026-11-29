#include "common.h"
struct V3 { f32 x, y, z; };
struct Q { f32 x, y; u32 c; };
struct S { char pad[0xE0]; f32 cx; f32 cy; char pad2[8]; f32 w; f32 h; char pad3[8]; u8 on; };
extern "C" void func_00525660(s32);
extern "C" void func_00525760(s32, s32);
extern "C" void func_00525A30(s32, Q*, s32, f32);
extern "C" void func_00525EC0();
extern "C" void func_00513E80(S* s) {
    if (s->on) {
        V3 a[4] = {
            { s->cx - s->w / 2.0f, s->cy - s->h / 2.0f },
            { s->cx + s->w / 2.0f, s->cy - s->h / 2.0f },
            { s->cx - s->w / 2.0f, s->cy + s->h / 2.0f },
            { s->cx + s->w / 2.0f, s->cy + s->h / 2.0f },
        };
        u32 col = 0xFF4A5DFF;
        Q q[4] = {
            { a[0].x, a[0].y, col },
            { a[1].x, a[1].y, col },
            { a[2].x, a[2].y, col },
            { a[3].x, a[3].y, col },
        };
        func_00525660(1);
        func_00525760(1, 1);
        func_00525A30(1, q, 4, -1.0f);
        func_00525EC0();
    }
}
