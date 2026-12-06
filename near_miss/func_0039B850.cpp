// near miss: 39/71 (-O4,p), original nop-padded blocks, no branch-likely; likely other toolchain
#include "common.h"
struct S0039B850 {
    u16 h0;
    u16 h2;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    u16* p14;
    u16* p18;
    s32 x1C;
    s32 x20;
    f32 f24;
};
extern "C" u16* func_0039B9B0(f32* a, u16* p);
extern "C" u16* func_0039BA60(f32* a, s32* b, s32* c);
extern "C" void func_0039B850(S0039B850* s, f32 t) {
    if (t < s->f8) return;
    if (s->h2 & 0x2000) return;
    do {
        s->h0 = s->h2;
        s->f4 = s->f8;
        s->fC = s->f10;
        u16* p = s->p18;
        s->p14 = p;
        s->h2 = *p;
        s->f8 = (f32)(*(s16*)p & 0x7FF);
        s32 k = *p & 0xC000;
        u16* np;
        if (k == 0x8000) {
            np = p + 1;
        } else if (k == 0) {
            np = func_0039B9B0(&s->f10, p);
        } else {
            np = func_0039BA60(&s->f10, &s->x1C, &s->x20);
        }
        s->p18 = np;
    } while (s->f8 <= t);
    s->f24 = 1.0f / (s->f8 - s->f4);
}
