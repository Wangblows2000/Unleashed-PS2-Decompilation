#include "common.h"
extern "C" void func_000D6BF0(void* p);
struct CB {
    long use;
    long weak;
    virtual ~CB();
    virtual void dispose();
    virtual void destroy();
};
struct SC { CB* pi; };
struct SP { void* px; SC pn; };
struct Str { u32 flags; int n; void* ptr; };
struct Pair { Str first; SP second; };
struct Node { Node* left; Node* right; u32 parent; Pair v; };
struct Tree { int count; void* root; int f8; Node* begin; };
extern "C" void func_0010B550(Node* n, void* root);
static inline void rel(CB* pi) {
    if (--pi->use == 0) {
        pi->dispose();
        if (--pi->weak == 0) pi->destroy();
    }
}
static inline void dsc(SC* c) { if (c) { CB* pi = c->pi; if (pi) rel(pi); } }
static inline void dsp1(SP* s) { if (s) dsc(&s->pn); }
static inline void dsp(SP* s) { if (s) dsp1(s); }
static inline void dstr(Str* s) { if (s) { if (s->flags & 1) func_000D6BF0(s->ptr); } }
static inline void dpair(Pair* p) { if (p) { dsp(&p->second); dstr(&p->first); } }
extern "C" void func_00169360(Tree* t, Node** it) {
    Node* n = *it;
    if (n == t->begin) {
        Node** b = &t->begin;
        Node* r = n->right;
        if (r) {
            while (r->left) r = r->left;
            *it = r;
        } else {
            Node* p;
            while (p = (Node*)((*it)->parent & ~1), *it != p->left) *it = p;
            *it = p;
        }
        *b = *it;
    }
    func_0010B550(n, t->root);
    dpair(&n->v);
    func_000D6BF0(n);
    t->count--;
}
