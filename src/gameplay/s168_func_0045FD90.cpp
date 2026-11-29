#include "common.h"
struct S { char pad[0x1A4]; f32 f1A4; char pad2[0x24C - 0x1A8]; f32 f24C; char pad3[0x255 - 0x250]; u8 b255; };
extern "C" void func_0045EDB0(S* s, int k);
extern "C" void func_0045FD90(S* s, f32 dt) {
    if (s->f24C >= s->f1A4) {
        func_0045EDB0(s, 1);
        s->b255++;
    } else {
        s->f24C += dt;
    }
}
