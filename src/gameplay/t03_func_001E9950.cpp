#include "common.h"
struct N { N* left; N* right; s32 pad[2]; u32 key; };
struct Tree { s32 cmp; N hdr; };
struct It { N* n; };
extern "C" void func_001E9950(It* r, Tree* t, const u32& k) {
    N* x = t->hdr.left;
    N* y = &t->hdr;
    while (x) {
        if (!(x->key < k)) { y = x; x = x->left; }
        else x = x->right;
    }
    if (y == &t->hdr || k < y->key) r->n = &t->hdr;
    else r->n = y;
}
