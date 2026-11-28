#include "common.h"
struct E { int w0; char b4[0xC]; char b10[0x10]; char b20[0x20]; long l40; int w48; int pad; };
extern "C" void func_0029F720(void*, void*);
extern "C" void func_002D2D00(void*, void*);
static inline void cp(E* d, E* s) {
    d->w0 = s->w0;
    func_0029F720(d->b4, s->b4);
    func_0029F720(d->b10, s->b10);
    func_002D2D00(d->b20, s->b20);
    d->l40 = s->l40;
    d->w48 = s->w48;
}
extern "C" E* func_002D2C70(E* first, E* last, E* dst) {
    while (first < last) { cp(dst, first); first++; dst++; }
    return dst;
}
