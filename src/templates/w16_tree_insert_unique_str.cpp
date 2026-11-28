// Family template: insert_unique(const value_type& v) of a red-black tree map keyed by an MSL string at node + 0xC,
// ordered by the three-way compare func_@A0@(a, b) < 0 (w16_msl_str_compare_str). Same walk as
// w12_msl_tree_insert_unique_u32; if no candidate j or j->key < v.first, the node is inserted by
// func_@A1@(tree, y, comp, leftmost, v) and the result is {node, D_@A2@}; otherwise {j, D_@A3@} (bools loaded from
// small-data globals, meaning UNKNOWN). Returned through the hidden pointer. MSL layout and names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct W16IusKey {
    u32 w[3];
};
struct W16IusNode {
    W16IusNode* left;
    W16IusNode* right;
    W16IusNode* parent;
    W16IusKey key;
};
struct W16IusTree {
    u32 unk0;
    W16IusNode header;
};
struct W16IusResult {
    W16IusNode* node;
    bool inserted;
    W16IusResult(W16IusNode* n, bool b) : node(n), inserted(b) {}
};
extern "C" s32 func_@A0@(const W16IusKey* a, const W16IusKey* b);
inline s32 w16_ius_less_@A0@(const W16IusKey& a, const W16IusKey& b) { return func_@A0@(&a, &b) < 0; }
extern "C" W16IusNode* func_@A1@(W16IusTree* t, W16IusNode* parent, bool comp, bool leftmost, const W16IusKey& v);
extern "C" bool D_@A2@;
extern "C" bool D_@A3@;
extern "C" W16IusResult func_@SELF@(W16IusTree* t, const W16IusKey& v) {
    W16IusNode* j = 0;
    W16IusNode* y = &t->header;
    W16IusNode* x = t->header.left;
    bool comp = true;
    bool leftmost = true;
    while (x != 0) {
        y = x;
        if (w16_ius_less_@A0@(v, x->key)) {
            comp = true;
            x = x->left;
        } else {
            j = x;
            comp = false;
            x = x->right;
            leftmost = false;
        }
    }
    if (j == 0 || w16_ius_less_@A0@(j->key, v)) {
        W16IusNode* n = func_@A1@(t, y, comp, leftmost, v);
        return W16IusResult(n, D_@A2@);
    }
    return W16IusResult(j, D_@A3@);
}
