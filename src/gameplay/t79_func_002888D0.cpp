#include "common.h"
struct Node { Node* left; Node* right; Node* parent; char* key; };
struct Tree { s32 m0; Node* root; };
struct V { char* key; };
struct Ret { Node* it; u8 ok; };
extern "C" u8 D_00871408;
extern "C" u8 D_0087140C;
extern "C" s32 func_00681890(char* a, char* b);
extern "C" Node* RbTree_InsertNode_U32KeyScenePtr(Tree* t, Node* y, bool comp, bool root, V* v);
extern "C" void func_002888D0(Ret* r, Tree* t, V* v) {
    Node* j = 0;
    Node* y = (Node*)&t->root;
    Node* x = t->root;
    bool comp = true;
    bool leftmost = true;
    goto test;
body:
    y = x;
    s32 lt = func_00681890(v->key, x->key) < 0;
    if (lt) {
        x = x->left;
        comp = true;
    } else {
        j = x;
        x = x->right;
        comp = false;
        leftmost = false;
    }
test:
    if (x) goto body;
    s32 lt2;
    if (j == 0 || (lt2 = func_00681890(j->key, v->key) < 0) != 0) {
        r->it = RbTree_InsertNode_U32KeyScenePtr(t, y, comp, leftmost, v);
        r->ok = D_00871408;
    } else {
        r->it = j;
        r->ok = D_0087140C;
    }
}
