#include "common.h"
extern "C" s32 func_00681890(const void* a, const void* b);
struct N25 { N25* l; N25* r; s32 pad; const void* key; };
static inline s32 lt0(s32 r) { return r < 0; }
struct T25 { s32 pad; N25* root; };
extern "C" void func_00285930(N25** out, T25* t, const void** k) {
    N25* x = t->root;
    N25* y = (N25*)&t->root;
    goto test;
body:
    if (!lt0(func_00681890(x->key, *k))) {
        y = x;
        x = x->l;
    } else {
        x = x->r;
    }
test:
    if (x) goto body;
    *out = y;
}
