#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct S12E { f32 a, b, c, d; char v[0x10]; u8 e; char p1[3]; f32 f, g, h, i; s32 j; };
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" S12E* func_001E69A0(S12E* d, S12E* s) {
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
    d->d = s->d;
    func_000DB420(d->v, s->v);
    d->e = s->e;
    d->f = s->f;
    d->g = s->g;
    d->h = s->h;
    d->i = s->i;
    d->j = s->j;
    return d;
}
