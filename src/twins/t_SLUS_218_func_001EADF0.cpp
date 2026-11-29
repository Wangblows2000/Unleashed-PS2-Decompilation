#include "common.h"
struct Node { Node* l; Node* r; int pad; int key; };
struct Tree { int pad; Node* root; };
struct It { Node* p; It(Node* q) : p(q) {} };
extern "C" Node* func_001EC120(Tree* t, Node* y, bool comp, bool left, int* key);
extern "C" It func_001EADF0(Tree* t, int* key) {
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
    return It(func_001EC120(t, y, comp, left, key));
}
