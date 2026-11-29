#include "common.h"
struct Node { Node* l; Node* r; void* p; const char* key; };
struct Tree { char pad[4]; Node hdr; };
struct Key { const char* s; };
struct It { Node* n; It(Node* p) : n(p) {} };
extern "C" s32 func_00681890(const char* a, const char* b);
extern "C" Node* func_00285FD0(Tree* t, Node* y, bool comp, bool left, const Key& k);
extern "C" It func_00285DB0(Tree* t, const Key& k) {
    Node* y = &t->hdr;
    Node* x = t->hdr.l;
    bool comp = true;
    bool left = true;
    while (x != 0) {
        y = x;
        s32 lt = func_00681890(k.s, x->key) < 0;
        if (lt) {
            comp = true;
            x = x->l;
        } else {
            comp = false;
            left = false;
            x = x->r;
        }
    }
    return It(func_00285FD0(t, y, comp, left, k));
}
