#include "common.h"
extern "C" int D_00870C60;
struct N { N* l; N* r; int x8; u32 key; };
struct M { int pad; N* root; };
struct P { u32 k; int v; };
extern "C" N* func_00194CD0(M*, N*, bool, bool, P*);
extern "C" u32* func_00194AE0(M* m, u32* k) {
    N* cand = 0;
    N* node = m->root;
    N* par = (N*)((char*)m + 4);
    bool a = true, b = true;
    while (node) {
        par = node;
        if (*k < node->key) { node = node->l; a = true; }
        else { cand = node; a = false; node = node->r; b = false; }
    }
    if (cand == 0 || cand->key < *k) {
        P p;
        p.k = *k;
        p.v = D_00870C60;
        return &func_00194CD0(m, par, a, b, &p)->key;
    }
    return &cand->key;
}
