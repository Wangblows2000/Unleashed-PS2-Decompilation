#include "common.h"
struct Tok { s32 a; u8 b; u8 c; u8 d; u8 e; };
extern "C" void* func_0013EAE0(void* p, u32 oldsz, u32 newsz);
struct Vec { Tok* data; u32 size; u32 cap; };
extern "C" Tok* func_0012D4D0(Vec* v, const Tok& t) {
    u32 n = v->size;
    u32 c = v->cap;
    if (c <= n) {
        u32 nc = n * 2;
        nc = nc ? nc : 4;
        v->data = (Tok*)func_0013EAE0(v->data, c * sizeof(Tok), nc * sizeof(Tok));
        v->cap = nc;
    }
    Tok* p = &v->data[v->size++];
    if (p) {
        p->a = t.a; p->b = t.b; p->c = t.c; p->d = t.d; p->e = t.e;
    }
    return p;
}
