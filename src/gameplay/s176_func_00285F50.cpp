#include "common.h"
struct Node { Node* left; Node* right; Node* parent; f32 key; };
struct Tree { int size; Node hdr; };
struct It { Node* n; It(Node* p) : n(p) {} It(const It& o) : n(o.n) {} };
extern "C" Node* RbTree_InsertNode_F32KeyScenePtr(Tree*, Node*, bool, bool, const f32*);

extern "C" It func_00285F50(Tree* t, const f32* key) {
    Node* y = &t->hdr;
    Node* x = t->hdr.left;
    bool left = true;
    bool leftmost = true;
    while (x) {
        y = x;
        if (*key < x->key) { left = true; x = x->left; }
        else { left = false; leftmost = false; x = x->right; }
    }
    return It(RbTree_InsertNode_F32KeyScenePtr(t, y, left, leftmost, key));
}
