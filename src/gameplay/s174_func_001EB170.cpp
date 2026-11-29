#include "common.h"
struct Node { Node* l; Node* r; int pad[2]; f32 key; };
struct Tree { int pad; Node* root; };
struct It { Node* p; It(Node* q) : p(q) {} };
extern "C" Node* func_001EC250(Tree* t, Node* y, bool comp, bool left, f32* key);
extern "C" It func_001EB170(Tree* t, f32* key) {
    Node* y = (Node*)&t->root;
    Node* x = t->root;
    bool comp = true;
    bool left = true;
    while (x != 0) {
        y = x;
        if (*key < x->key) {
            x = x->l;
            comp = true;
        } else {
            x = x->r;
            comp = false;
            left = false;
        }
    }
    return It(func_001EC250(t, y, comp, left, key));
}
