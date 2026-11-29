#include "common.h"
struct S { char pad[0x1A8]; f32 f1A8; char pad2[0x24C - 0x1AC]; f32 f24C; char pad3[0x254 - 0x250]; u8 b254; u8 b255; };
extern "C" void func_0045F840(S* s, f32 dt) {
    if (s->f24C >= s->f1A8) {
        s->b254 = 1;
        s->f24C = 0.0f;
        s->b255 = 0;
    }
    s->f24C += dt;
}
