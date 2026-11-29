#include "common.h"
class R { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); int rc; };
struct E { int flags; union { f32 f; R* p; s32 i; } u; };
struct Node { E val; s32 kf; s32 kv; Node* next; };
struct T { char pad[0x20]; Node* nodes; s32 size; };
inline Node* find(T* t, E* key) {
    s32 h;
    switch (key->flags) {
    case 0x8000010:
        h = *(s32*)((char*)key->u.p + 0x18);
        break;
    case 0x5000004:
        h = (s32)key->u.f;
        break;
    case 0x1000008:
    case 0x5000002:
        h = key->u.i;
        break;
    default:
        h = key->u.i >> 3;
        break;
    }
    Node* n = &t->nodes[(t->size - 1) & h];
    do {
        if (n->kv == key->u.i && n->kf == key->flags) return n;
        n = n->next;
    } while (n);
    return 0;
}
inline E* deref(E* e) {
    if (e->flags != 0x8010000) return e;
    return (E*)((char*)e->u.p + 0xC);
}
extern "C" s32 func_0014B650(T* t, E* key, E* out) {
    if (key->flags == 0x1000001) return 0;
    Node* n = find(t, key);
    if (n) {
        E* s = deref(&n->val);
        f32 of = out->u.f;
        int old = out->flags;
        f32 nf = s->u.f;
        out->u.f = nf;
        int nfl = s->flags;
        out->flags = nfl;
        if (nfl & 0x8000000) out->u.p->rc++;
        if (old & 0x8000000) { R* r = (R*)*(R**)&of; if (--r->rc == 0) r->v1(); }
        return 1;
    }
    return 0;
}
