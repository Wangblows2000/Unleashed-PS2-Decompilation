#include "common.h"
struct K { int s; };
struct N { N* left; N* right; int unk8; K* key; };
struct T { int unk0; N header; };
extern "C" int func_00681890(int a, int b);
struct Lt { bool operator()(K* a, K* b) const { return func_00681890(a->s, b->s) < 0; } };
extern "C" void func_0010C6C0(N** out, T* t, K** kp) {
    Lt lt;
    N* x = t->header.left;
    N* y = &t->header;
    while (x) {
        bool c = lt(x->key, *kp);
        if (!c) { y = x; x = x->left; }
        else x = x->right;
    }
    bool c;
    if (y == &t->header || (c = lt(*kp, y->key))) *out = &t->header;
    else *out = y;
}
