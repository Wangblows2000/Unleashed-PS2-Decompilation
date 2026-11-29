#include "common.h"
struct N { N* l; N* r; int pad; f32 key; };
struct T { int pad; N* root; };
extern "C" void func_00285A10(N** out, T* t, f32* k) {
    N* n = t->root;
    N* res = (N*)((char*)t + 4);
    while (n) {
        if (!(n->key < *k)) { res = n; n = n->l; }
        else n = n->r;
    }
    *out = res;
}
