#include "common.h"
struct F4 { f32 f[4]; };
struct S {
    char pad[0x100];
    int a; F4 q; char pad2[4]; int f; int g; u8 h;
};
extern "C" void func_000E14F0(S* d, S* s);
extern "C" S* func_0047C040(S* d, S* s) {
    func_000E14F0(d, s);
    d->a = s->a;
    d->q = s->q;
    d->f = s->f;
    d->g = s->g;
    d->h = s->h;
    return d;
}
