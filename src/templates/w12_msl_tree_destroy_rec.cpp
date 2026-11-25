// Family template: recursive red-black tree node destruction (MSL __tree::destroy TENTATIVE):
// `if (n->left) destroy(n->left); if (n->right) destroy(n->right);` then the value is destroyed through the
// value allocator (accessor func_@A0@ returns the tree, destroy func_@A1@ is empty) and the node is freed
// through the node allocator (accessor func_@A2@ returns tree + 4, deallocate func_@A3@ tail-calls operator
// delete func_@A4@). The helpers are inline and also exist out of line; the compiler expands the recursion two
// levels deep and inlines the helpers only at shallow depths, which reproduces the original call pattern.
// Matches only with `#pragma inline_depth(2)` (depth 1 and 3 and the default fail; X-note in the w12 report):
// the original translation unit inlined with depth 2 here. The function is declared inline (MSL member
// function) and its out-of-line copy is forced by taking its address.
// SYMBOL: func_@SELF@
#include "common.h"
#pragma inline_depth(2)
#ifndef DEF_W12_TREE_DESTROY
#define DEF_W12_TREE_DESTROY
struct W12DNode {
    W12DNode* left;
    W12DNode* right;
    u32 parent_color;
    u32 value;
};
struct W12DTree {
    u32 size;
    u32 node_alloc;
};
#endif
extern "C" void func_@A4@(void* p);
extern "C" inline W12DTree* func_@A0@(W12DTree* t) { return t; }
extern "C" inline void func_@A1@(W12DTree* a, u32* p) {}
extern "C" inline u32* func_@A2@(W12DTree* t) { return &t->node_alloc; }
extern "C" inline void func_@A3@(u32* a, W12DNode* n, u32 count) { func_@A4@(n); }
extern "C" inline void func_@SELF@(W12DTree* t, W12DNode* n) {
    if (n->left) func_@SELF@(t, n->left);
    if (n->right) func_@SELF@(t, n->right);
    func_@A1@(func_@A0@(t), &n->value);
    func_@A3@(func_@A2@(t), n, 1);
}
void* w12_ref_@SELF@ = (void*)func_@SELF@;
