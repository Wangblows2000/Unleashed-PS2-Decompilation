// Family template: MSL red-black tree rotate_right(x, root) (overlay copy). Node: left +0, right +4, parent pointer
// with the colour in bit 0 at +8. Interpretation STRONG HYPOTHESIS from the code shape (tree node layout as in
// the w2 MSL tree templates); exact MSL names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W10_TREE_NODE
#define DEF_W10_TREE_NODE
struct W10TreeNode {
    W10TreeNode* left_;
    W10TreeNode* right_;
    u32 parent_;
    W10TreeNode* parent() const { return (W10TreeNode*)(parent_ & ~1u); }
    void set_parent(W10TreeNode* p) { parent_ = (u32)p | (parent_ & 1); }
};
#endif
extern "C" void func_@SELF@(W10TreeNode* x, W10TreeNode*& root) {
    W10TreeNode* y = x->left_;
    if (root == x) root = y;
    x->left_ = y->right_;
    if (y->right_ != 0) y->right_->set_parent(x);
    y->set_parent(x->parent());
    if (x == x->parent()->left_) {
        x->parent()->left_ = y;
    } else {
        x->parent()->right_ = y;
    }
    y->right_ = x;
    x->set_parent(y);
}
