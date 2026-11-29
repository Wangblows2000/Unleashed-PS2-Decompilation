#include "common.h"
struct Ent { s32 key; s32 idx; };
struct Node { s32 n; s32* vals; Ent* ents; s32 nchild; Node* child; s32 pad; };
struct Key { s32 a; s32 b; };
extern "C" void* func_0067B5B0(const void* key, const void* base, u32 n, u32 sz, int (*cmp)(const void*, const void*));
extern "C" int func_00288FC0(const void*, const void*);
extern "C" s32 func_00289090(s32 k, Node* n, s32* out);
template <int D> struct Find {
    static inline s32 f(s32 k, Node* n, s32* out) {
        Key key;
        key.a = k;
        key.b = -1;
        Ent* e = (Ent*)func_0067B5B0(&key, n->ents, n->n, 8, func_00288FC0);
        if (e) {
            if (out) *out = e->key;
            return n->vals[e->idx];
        }
        for (s32 i = 0; i < n->nchild; i++) {
            s32 r = Find<D - 1>::f(k, &n->child[i], out);
            if (r) return r;
        }
        return 0;
    }
};
template <> struct Find<0> {
    static inline s32 f(s32 k, Node* n, s32* out) { return func_00289090(k, n, out); }
};
extern "C" s32 func_00289090(s32 k, Node* n, s32* out) {
    return Find<3>::f(k, n, out);
}
