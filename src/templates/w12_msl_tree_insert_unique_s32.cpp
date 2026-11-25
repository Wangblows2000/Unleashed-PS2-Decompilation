// Family template: insert_unique-style walk of a red-black tree with a one-word signed key at node + 0xC
// (node {left, right, parent, key}; header at tree + 4, root = header's first link). Walk:
// `y = x; if (v < x->key) { comp = true; x = x->left; } else { j = x; comp = false; x = x->right; leftmost = false; }`;
// if no such j or j->key < v, the node is inserted by func_@A0@(tree, y, comp, leftmost, v) and the result is
// {node, D_@A1@}; otherwise {j, D_@A2@}. The two bools are loaded from small-data globals D_@A1@/D_@A2@
// (meaning UNKNOWN; true/false constants by position). Returned through the hidden pointer.
// MSL layout and names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_TREE_INS_S32
#define DEF_W12_TREE_INS_S32
struct W12InsNode {
    W12InsNode* left;
    W12InsNode* right;
    W12InsNode* parent;
    s32 key;
};
struct W12InsTree {
    u32 unk0;
    W12InsNode header;
};
struct W12InsResult {
    W12InsNode* node;
    bool inserted;
    W12InsResult(W12InsNode* n, bool b) : node(n), inserted(b) {}
};
#endif
extern "C" W12InsNode* func_@A0@(W12InsTree* t, W12InsNode* parent, bool comp, bool leftmost, const s32& v);
extern "C" bool D_@A1@;
extern "C" bool D_@A2@;
extern "C" W12InsResult func_@SELF@(W12InsTree* t, const s32& v) {
    bool comp = true;
    W12InsNode* j = 0;
    W12InsNode* y = &t->header;
    W12InsNode* x = t->header.left;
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
        W12InsNode* n = func_@A0@(t, y, comp, leftmost, v);
        return W12InsResult(n, D_@A1@);
    }
    return W12InsResult(j, D_@A2@);
}
