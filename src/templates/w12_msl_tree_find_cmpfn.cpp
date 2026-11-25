// Family template: find(const K& k) of a red-black tree map/set whose ordering is a three-way compare
// function func_@A0@(a, b) < 0 on keys at node + 0xC (node {left, right, parent, key...}; header node at
// tree + 4, root = header's first link). Same walk as w2_msl_tree_find_s32 with `cmp(n->key, k) < 0` as
// "less" (the comparator returns int, which keeps the slt materialised). Iterator returned through the hidden pointer. MSL layout TENTATIVE; key type unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_TREE_CMPFN
#define DEF_W12_TREE_CMPFN
struct W12Key { u32 unk0; };
struct W12FindNode {
    W12FindNode* left;
    W12FindNode* right;
    W12FindNode* parent;
    W12Key key;
};
template <class C> struct W12FindTree {
    C comp;
    W12FindNode header;
};
struct W12FindIter {
    W12FindNode* node;
    W12FindIter(W12FindNode* n) : node(n) {}
};
#endif
extern "C" s32 func_@A0@(const W12Key* a, const W12Key* b);
struct W12Less_@A0@ { s32 operator()(const W12Key& a, const W12Key& b) const { return func_@A0@(&a, &b) < 0; } };
typedef W12FindTree<W12Less_@A0@> W12Tree_@A0@;
extern "C" W12FindIter func_@SELF@(W12Tree_@A0@* self, const W12Key& k) {
    W12FindNode* n = self->header.left;
    W12FindNode* result = &self->header;
    while (n != 0) {
        if (!self->comp(n->key, k)) {
            result = n;
            n = n->left;
        } else {
            n = n->right;
        }
    }
    if (result == &self->header || self->comp(k, result->key)) return W12FindIter(&self->header);
    return W12FindIter(result);
}
