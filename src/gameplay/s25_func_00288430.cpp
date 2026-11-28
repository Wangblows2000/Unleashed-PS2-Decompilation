#include "common.h"
struct K25 { s32 a; s32 b; };
struct N25 { N25* l; N25* r; s32 pad; K25 k; };
struct T25 { s32 pad; N25* root; };
static inline s32 less(const K25& x, const K25& y) {
    if (x.a == y.a) return x.b < y.b;
    return x.a < y.a;
}
extern "C" void func_00288430(N25** out, T25* t, K25* key) {
    N25* x = t->root;
    N25* y = (N25*)&t->root;
    goto test;
body:
    if (!less(x->k, *key)) {
        y = x;
        x = x->l;
    } else {
        x = x->r;
    }
test:
    if (x) goto body;
    if (y == (N25*)&t->root || less(*key, y->k)) {
        *out = (N25*)&t->root;
    } else {
        *out = y;
    }
}
