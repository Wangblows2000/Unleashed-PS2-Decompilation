// Family template: red-black tree erase(iterator) (MSL __tree TENTATIVE): if the node is the tree's leftmost
// (tree + 0xC), advance the by-value iterator (successor walk with the colour bit masked out of the parent
// link) and store it as the new leftmost; then rebalance-for-erase func_@A0@(node, root), operator delete
// func_@A1@(node), --size. The iterator class has a user copy constructor, so it arrives by reference.
// The three nops in the inner loop are the compiler's R5900 short-loop workaround.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_TREE_ERASE
#define DEF_W12_TREE_ERASE
struct W12ENode {
    W12ENode* left;
    W12ENode* right;
    u32 parent_color;
    W12ENode* parent() const { return (W12ENode*)(parent_color & ~1u); }
};
struct W12ETree {
    u32 size;
    W12ENode* root;
    W12ENode* unk8;
    W12ENode* leftmost;
};
struct W12EIter {
    W12ENode* node;
    W12EIter(const W12EIter& o) : node(o.node) {}
    W12EIter& operator++() {
        if (node->right) {
            W12ENode* x = node->right;
            while (x->left) x = x->left;
            node = x;
        } else {
            W12ENode* p;
            while (node != (p = node->parent())->left) node = p;
            node = p;
        }
        return *this;
    }
};
#endif
extern "C" void func_@A0@(W12ENode* n, W12ENode* root);
extern "C" void func_@A1@(void* p);
extern "C" void func_@SELF@(W12ETree* t, W12EIter it) {
    W12ENode* n = it.node;
    if (n == t->leftmost) {
        W12ENode*& lm = t->leftmost;
        ++it;
        lm = it.node;
    }
    func_@A0@(n, t->root);
    func_@A1@(n);
    t->size--;
}
