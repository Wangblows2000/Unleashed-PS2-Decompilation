#include "common.h"
class Cnt { public: long use; long weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SP {
    void* p; Cnt* c;
    SP() : p(0), c(0) {}
    SP(const SP& o) : p(o.p) { Cnt* t = o.c; c = t; if (t) ++t->use; }
    ~SP() { Cnt* s = c; if (s) { if (--s->use == 0) { s->dispose(); if (--s->weak == 0) s->destroy(); } } }
};
struct Key { const char* s; };
struct Val {
    Key* k; SP sp;
    Val(Key* const& a, const SP& b) : k(a), sp(b) {}
};
struct Node { Node* l; Node* r; Node* parent; Val v; };
struct Tree { s32 unk0; Node* root; };
extern "C" s32 func_00681890(const char* a, const char* b);
extern "C" Node* RbTree_InsertNode_S32KeySharedPtr_3(Tree* t, Node* y, bool comp, bool leftmost, const Val& v);
static inline bool less(Key* const& a, Key* const& b) { bool r = func_00681890(a->s, b->s) < 0; return r; }
extern "C" Val* func_0010C500(Tree* t, Key* const& k) {
    Node* j = 0;
    Node* y = (Node*)&t->root;
    Node* x = t->root;
    bool comp = true;
    bool leftmost = comp;
    while (x) {
        y = x;
        if (less(k, x->v.k)) {
            comp = true;
            x = x->l;
        } else {
            j = x;
            comp = false;
            x = x->r;
            leftmost = false;
        }
    }
    if (j == 0 || less(j->v.k, k)) return &RbTree_InsertNode_S32KeySharedPtr_3(t, y, comp, leftmost, Val(k, SP()))->v;
    return &j->v;
}
