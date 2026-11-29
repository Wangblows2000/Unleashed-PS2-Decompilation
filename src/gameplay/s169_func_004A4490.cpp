#include "common.h"
struct S { char pad[0x20]; s32 f20; s32 f24; char pad2[4]; s32 f2C; };
extern "C" void func_004A4490(S* s) {
    s->f24++;
    if (s->f2C <= s->f24) {
        s->f20 = -1;
        s->f24 = -1;
    }
}
