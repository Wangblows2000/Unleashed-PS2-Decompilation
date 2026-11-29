#include "common.h"
extern "C" void func_000D6BF0(void*);
inline void operator delete(void* p) { func_000D6BF0(p); }
struct CB {
    long use; long weak;
    virtual ~CB(); virtual void dispose(); virtual void destroy();
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } }
};
struct SC { CB* pi; ~SC() { if (pi) pi->release(); } };
struct SPt { void* px; SC pn; };
struct Pair2019F0 { u32 key; SPt sp; };
struct Node2019F0 {
    Node2019F0* left; Node2019F0* right; u32 pc; Pair2019F0 value;
    Node2019F0* parent() const { return (Node2019F0*)(pc & ~1); }
};
struct It2019F0 {
    Node2019F0* n;
    It2019F0(const It2019F0& o) : n(o.n) {}
    It2019F0& operator++() {
        Node2019F0* x = n->right;
        if (x) {
            while (x->left) x = x->left;
            n = x;
        } else {
            Node2019F0* p;
            while (n != (p = n->parent())->left) n = p;
            n = p;
        }
        return *this;
    }
};
struct Tree2019F0 { u32 size; Node2019F0* root; Node2019F0* pad8; Node2019F0* leftmost; };
extern "C" void func_0010B550(Node2019F0*, Node2019F0*);
extern "C" void func_002019F0(Tree2019F0* t, It2019F0 pos) {
    Node2019F0* n = pos.n;
    if (n == t->leftmost) {
        Node2019F0*& lm = t->leftmost;
        ++pos;
        lm = pos.n;
    }
    func_0010B550(n, t->root);
    (&n->value)->~Pair2019F0();
    func_000D6BF0(n);
    --t->size;
}
