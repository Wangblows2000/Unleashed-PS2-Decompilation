#include "common.h"

struct Anim {
    u16 h0;
    u16 h2;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    u16* p14;
    u16* p18;
    f32 f1C;
    f32 f20;
    f32 f24;
};
extern "C" u16* func_0039B970(f32* v, u16* p);
extern "C" u16* func_0039B9F0(f32* a, f32* b, f32* c, u16* p);

extern "C" void func_0039B730(Anim* s, f32 t)
{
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
        u16* n;
        s32 k = *p & 0xC000;
        if (k == 0x8000) {
            n = p + 1;
        } else if (k == 0) {
            n = func_0039B970(&s->f10, p);
        } else {
            n = func_0039B9F0(&s->f10, &s->f1C, &s->f20, p);
        }
        s->p18 = n;
    } while (s->f8 <= t);
    s->f24 = 1.0f / (s->f8 - s->f4);
}
