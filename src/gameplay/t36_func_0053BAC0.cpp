#include "common.h"
struct S53BAC0 {
    s32 x0; s32 a4; s32 a8; s32 aC; s32 a10; s32 a14; s32 a18; s32 a1C;
    void* p20; s32 pad24; s64 q28; s64 q30; u16 h38; u8 b3A; u8 b3B;
};
extern "C" void func_0053BAC0(S53BAC0* s, void* p) {
    s->p20 = p;
    s->b3B = 0;
    s32 f = 1;
    s->b3A = f;
    if (p) f = 0;
    s->b3A = f;
    s->h38 = 0x1002;
    s->q30 = 0;
    s->q28 = 6;
    s->a4 = 0;
    s->a8 = 0;
    s->aC = 0;
    s->a10 = 0;
    s->a14 = 0;
    s->a18 = 0;
    s->a1C = 0;
}
