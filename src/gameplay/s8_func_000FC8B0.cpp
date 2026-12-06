#include "common.h"
extern "C" void* func_000D6BD0(int);
extern "C" void* ActionDispScheduler_Construct(void*);
extern "C" void* func_000DD630(void*);
struct S { void* a; int b, c, d, e, f, g; void* h; };
extern "C" S* func_000FC8B0(S* s) {
    s->b = 0; s->c = 0; s->d = 0; s->e = 0; s->f = 0; s->g = 0;
    void* p = func_000D6BD0(0xE0);
    if (p) p = ActionDispScheduler_Construct(p);
    s->a = p;
    void* q = func_000D6BD0(0xDC);
    if (q) q = func_000DD630(q);
    s->h = q;
    return s;
}
