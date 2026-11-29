#include "common.h"
class UnkVirt_00193180 { public: virtual ~UnkVirt_00193180(); virtual void v1(); virtual UnkVirt_00193180* clone(); };
struct Own193180 {
    UnkVirt_00193180* p;
    Own193180() : p(0) {}
    Own193180(const Own193180& o) : p(o.p ? o.p->clone() : 0) {}
    ~Own193180() { delete p; }
};
struct Pair193180 { u32 key; Own193180 v; Pair193180(const u32& k, const Own193180& o) : key(k), v(o) {} };
struct Node193180 { Node193180* left; Node193180* right; u32 pc; Pair193180 value; };
struct Tree193180 { u32 size; Node193180* root; };
extern "C" Node193180* func_00194B80(Tree193180*, Node193180*, bool, bool, const Pair193180&);
extern "C" Pair193180* func_00193180(Tree193180* t, const u32* key) {
    Node193180* lb = 0;
    Node193180* parent = (Node193180*)&t->root;
    Node193180* x = t->root;
    bool comp = true;
    bool leftmost = true;
    while (x) {
        parent = x;
        if (*key < x->value.key) {
            comp = true;
            x = x->left;
        } else {
            lb = x;
            comp = false;
            x = x->right;
            leftmost = false;
        }
    }
    if (lb == 0 || lb->value.key < *key)
        return &func_00194B80(t, parent, comp, leftmost, Pair193180(*key, Own193180()))->value;
    return &lb->value;
}
