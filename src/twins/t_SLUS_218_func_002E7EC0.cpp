#include "common.h"
struct N { N* left; N* right; u32 parent; char v[4]; };
struct It { N* n; };
struct Tree { s32 size; N* root; char pad[4]; N* leftmost; };
extern "C" void func_0010B550(N* n, N* root);
extern "C" void func_002E6FC0(void* v, s32 f);
extern "C" void func_000D6BF0(void* p);
extern "C" void func_002E7EC0(Tree* t, It* it) {
    N* n = it->n;
    if (n == t->leftmost) {
        N** lm = &t->leftmost;
        N* r = n->right;
        if (r) {
            while (r->left) r = r->left;
            it->n = r;
        } else {
            for (;;) {
                N* x = it->n;
                N* p = (N*)(x->parent & ~1);
                if (x == p->left) {
                    it->n = p;
                    break;
                }
                it->n = p;
            }
        }
        *lm = it->n;
    }
    func_0010B550(n, t->root);
    func_002E6FC0(n->v, -1);
    func_000D6BF0(n);
    t->size--;
}
