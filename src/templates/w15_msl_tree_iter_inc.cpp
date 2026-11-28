// Family template: MSL red-black tree iterator increment on an iterator held by reference (node: left +0,
// right +4, parent with colour bit 0 at +8, as in w10_msl_tree_rotate_left): leftmost node of the right
// subtree, else climb while the node is not its parent's left child. Seed ENM_DAY 0x008F38F0 (copies in main
// and ENM_NIGH). Interpretation STRONG HYPOTHESIS from the code shape; exact MSL names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15_TREE_NODE
#define DEF_W15_TREE_NODE
struct W15TreeNode {
    W15TreeNode* left_;
    W15TreeNode* right_;
    u32 parent_;
    W15TreeNode* parent() const { return (W15TreeNode*)(parent_ & ~1u); }
};
#endif
extern "C" void func_@SELF@(W15TreeNode** it) {
    W15TreeNode* n = (*it)->right_;
    if (n) {
        while (n->left_) n = n->left_;
        *it = n;
    } else {
        W15TreeNode* p;
        while (p = (*it)->parent(), *it != p->left_) *it = p;
        *it = p;
    }
}
