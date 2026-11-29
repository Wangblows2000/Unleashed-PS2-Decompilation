#include "common.h"
struct Node {
    Node* left;
    Node* right;
    u32 pc;
    Node* parent() const { return (Node*)(pc & ~1u); }
    void set_parent(Node* p) { pc = (u32)p | (pc & 1); }
    bool color() const { s32 b = (pc & 1) != 0; return b; }
    bool red() const { return (pc & 1) != 0; }
    void set_red() { pc |= 1; }
    void set_black() { pc = pc & ~1u; }
    void set_color(bool c) {
        if (c) set_red();
        else set_black();
    }
};
static inline void tree_inc(Node*& n) {
    if (n->right) {
        Node* t = n->right;
        while (t->left) t = t->left;
        n = t;
    } else {
        Node* p;
        while (n != (p = n->parent())->left) n = p;
        n = p;
    }
}
extern "C" void func_008F4590(Node* x, Node*& root);
extern "C" void func_008F4610(Node* x, Node*& root);
extern "C" void func_008F3D70(Node* z, Node* root) {
    Node* y = z;
    if (z->left != 0 && *(volatile u32*)&z->right != 0) tree_inc(y);
    Node* x = y->left ? y->left : y->right;
    Node* x_parent = y->parent();
    if (x) x->set_parent(x_parent);
    bool x_is_left;
    if (y == y->parent()->left) {
        y->parent()->left = x;
        x_is_left = true;
    } else {
        y->parent()->right = x;
        x_is_left = false;
    }
    bool removed_black = y->red() == false;
    if (y != z) {
        y->set_parent(z->parent());
        if (z == y->parent()->left) y->parent()->left = y;
        else y->parent()->right = y;
        y->left = z->left;
        if (y->left) y->left->set_parent(y);
        else x_parent = y;
        y->right = z->right;
        if (y->right) y->right->set_parent(y);
        else x_parent = y;
        y->set_color(z->color());
        if (root == z) root = y;
    } else {
        if (x == 0 && z == root) removed_black = false;
    }
    if (removed_black) {
        while (x != root && (x == 0 || !x->color())) {
            if (x_is_left) {
                Node* w = x_parent->right;
                u32 c = w->pc;
                if (((c & 1) != 0) == true) {
                    w->pc = c & ~1u;
                    x_parent->set_red();
                    func_008F4590(x_parent, root);
                    w = x_parent->right;
                }
                if ((w->left == 0 || !w->left->color()) && (w->right == 0 || !w->right->color())) {
                    w->set_red();
                    x = x_parent;
                    x_parent = x->parent();
                    x_is_left = x == x_parent->left;
                } else {
                    if (w->right == 0 || !w->right->color()) {
                        w->left->set_black();
                        w->set_red();
                        func_008F4610(w, root);
                        w = x_parent->right;
                    }
                    w->set_color(x_parent->color());
                    x_parent->set_black();
                    w->right->set_black();
                    func_008F4590(x_parent, root);
                    x = root;
                }
            } else {
                Node* w = x_parent->left;
                u32 c = w->pc;
                if (((c & 1) != 0) == true) {
                    w->pc = c & ~1u;
                    x_parent->set_red();
                    func_008F4610(x_parent, root);
                    w = x_parent->left;
                }
                if ((w->left == 0 || !w->left->color()) && (w->right == 0 || !w->right->color())) {
                    w->set_red();
                    x = x_parent;
                    x_parent = x->parent();
                    x_is_left = x == x_parent->left;
                } else {
                    if (w->left == 0 || !w->left->color()) {
                        w->right->set_black();
                        w->set_red();
                        func_008F4590(w, root);
                        w = x_parent->left;
                    }
                    w->set_color(x_parent->color());
                    x_parent->set_black();
                    w->left->set_black();
                    func_008F4610(x_parent, root);
                    x = root;
                }
            }
        }
        if (x) x->set_black();
    }
}
