#include "common.h"
struct N { N* left; N* right; u32 parent; };
struct Tree { s32 size; N* root; u8 cmp; char pad[3]; N* leftmost; };
extern "C" void func_002CE760(Tree* t);
extern "C" N* func_002CEF50(Tree* t, N* src);
extern "C" Tree* func_002CD990(Tree* t, Tree* o) {
    if (t == o) return t;
    func_002CE760(t);
    if (o->root) {
        N* r = func_002CEF50(t, o->root);
        t->root = r;
        r->parent = (u32)&t->root | (r->parent & 1);
    }
    t->size = o->size;
    t->cmp = o->cmp;
    if (t->root) {
        N** lm = &t->leftmost;
        N* x = t->root;
        while (x->left) x = x->left;
        *lm = x;
    } else {
        t->leftmost = (N*)&t->root;
    }
    return t;
}
