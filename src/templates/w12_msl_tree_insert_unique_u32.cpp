// Family template: insert_unique-style walk of a red-black tree with a one-word unsigned key at node + 0xC
// (node {left, right, parent, key}; header at tree + 4, root = header's first link). Walk:
// `y = x; if (v < x->key) { comp = true; x = x->left; } else { j = x; comp = false; x = x->right; leftmost = false; }`;
// if no such j or j->key < v, the node is inserted by func_@A0@(tree, y, comp, leftmost, v) and the result is
// {node, D_@A1@}; otherwise {j, D_@A2@}. The two bools are loaded from small-data globals D_@A1@/D_@A2@
// (meaning UNKNOWN; true/false constants by position). Returned through the hidden pointer.
// MSL layout and names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_TREE_INS_U32
#define DEF_W12_TREE_INS_U32
struct W12InsUNode {
    W12InsUNode* left;
    W12InsUNode* right;
    W12InsUNode* parent;
    u32 key;
};
struct W12InsUTree {
    u32 unk0;
    W12InsUNode header;
};
struct W12InsUResult {
    W12InsUNode* node;
    bool inserted;
    W12InsUResult(W12InsUNode* n, bool b) : node(n), inserted(b) {}
};
#endif
extern "C" W12InsUNode* func_@A0@(W12InsUTree* t, W12InsUNode* parent, bool comp, bool leftmost, const u32& v);
extern "C" bool D_@A1@;
extern "C" bool D_@A2@;
extern "C" W12InsUResult func_@SELF@(W12InsUTree* t, const u32& v) {
    bool comp = true;
    W12InsUNode* j = 0;
    W12InsUNode* y = &t->header;
    W12InsUNode* x = t->header.left;
    bool leftmost = true;
    while (x != 0) {
        y = x;
        if (v < x->key) {
            comp = true;
            x = x->left;
        } else {
            j = x;
            comp = false;
            x = x->right;
            leftmost = false;
        }
    }
    if (j == 0 || j->key < v) {
        W12InsUNode* n = func_@A0@(t, y, comp, leftmost, v);
        return W12InsUResult(n, D_@A1@);
    }
    return W12InsUResult(j, D_@A2@);
}
