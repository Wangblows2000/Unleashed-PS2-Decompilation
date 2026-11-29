#include "common.h"
struct Node {
    Node* left;
    Node* right;
    u32 pc;
    Node* parent() const { return (Node*)(pc & ~1u); }
    bool color() const { return (pc & 1) != 0; }
    void set_red() { pc |= 1; }
    void set_black() { pc &= ~1u; }
};
extern "C" void func_008F4590(Node* x, Node*& root);
extern "C" void func_008F4610(Node* x, Node*& root);
extern "C" void func_008F4380(Node* x, Node* root) {
    x->set_red();
    while (x != root && x->parent()->color() == true) {
        Node* p = x->parent();
        Node* g = p->parent();
        if (p == g->left) {
            Node* y = g->right;
            if (y && y->color() == true) {
                p->set_black();
                y->set_black();
                x = x->parent()->parent();
                x->set_red();
            } else {
                if (x == p->right) {
                    x = p;
                    func_008F4590(x, root);
                }
                x->parent()->set_black();
                x->parent()->parent()->set_red();
                func_008F4610(x->parent()->parent(), root);
            }
        } else {
            Node* y = g->left;
            if (y && y->color() == true) {
                p->set_black();
                y->set_black();
                x = x->parent()->parent();
                x->set_red();
            } else {
                if (x == p->left) {
                    x = p;
                    func_008F4610(x, root);
                }
                x->parent()->set_black();
                x->parent()->parent()->set_red();
                func_008F4590(x->parent()->parent(), root);
            }
        }
    }
    root->set_black();
}
