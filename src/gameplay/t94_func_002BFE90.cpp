#include "common.h"
typedef void (*Mgr)(void*, void*, int);
struct VT { Mgr mgr; };
struct Fn { VT* vt; char functor[0x10]; };
struct Str2 { u32 flags; int len; char* p; };
struct X2 { Fn f1; Fn f2; };
struct V2 { Str2 s; X2 x; };
struct Node2 { Node2* left; Node2* right; u32 parent; V2 v; };
struct Tree2 { int count; void* root; int f8; Node2* leftmost; };
extern "C" void func_0010B550(Node2*, void*);
extern "C" void func_000D6BF0(void*);
inline void dFn(Fn* f) {
    if (f) {
        if (f->vt) {
            if (f->vt->mgr) f->vt->mgr(f->functor, f->functor, 1);
            f->vt = 0;
        }
    }
}
inline void dX(X2* x) {
    if (x) {
        dFn(&x->f2);
        dFn(&x->f1);
    }
}
inline void dS(Str2* s) {
    if (s) {
        if (s->flags & 1) func_000D6BF0(s->p);
    }
}
inline void dV(V2* v) {
    if (v) {
        dX(&v->x);
        dS(&v->s);
    }
}
extern "C" void func_002BFE90(Tree2* t, Node2** it) {
    Node2* n = *it;
    if (n == t->leftmost) {
        Node2** lm = &t->leftmost;
        Node2* r = n->right;
        if (r) {
            while (r->left) r = r->left;
            *it = r;
        } else {
            for (;;) {
                Node2* c = *it;
                Node2* p = (Node2*)(c->parent & ~1);
                if (c == p->left) { *it = p; break; }
                *it = p;
            }
        }
        *lm = *it;
    }
    func_0010B550(n, t->root);
    dV(&n->v);
    func_000D6BF0(n);
    t->count--;
}
