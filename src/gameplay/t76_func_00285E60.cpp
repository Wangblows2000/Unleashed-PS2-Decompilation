#include "common.h"
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" u8 D_00850390[];
struct M { int a; ~M() { *(void**)this = D_00850390; CSDLIB_RCPtrAbs_Construct2(this, 0); } };
struct Val { int k; M m; };
struct ENode {
    ENode* left;
    ENode* right;
    u32 parent_color;
    Val val;
    ENode* parent() const { return (ENode*)(parent_color & ~1u); }
};
struct ETree {
    u32 size;
    ENode* root;
    ENode* unk8;
    ENode* leftmost;
};
struct EIter {
    ENode* node;
    EIter(const EIter& o) : node(o.node) {}
    EIter& operator++() {
        if (node->right) {
            ENode* x = node->right;
            while (x->left) x = x->left;
            node = x;
        } else {
            ENode* p;
            while (node != (p = node->parent())->left) node = p;
            node = p;
        }
        return *this;
    }
};
extern "C" void func_0010B550(ENode* n, ENode* root);
extern "C" void func_000D6BF0(void* p);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" u8 D_00850390[];
extern "C" void func_00285E60(ETree* t, EIter it) {
    ENode* n = it.node;
    if (n == t->leftmost) {
        ENode*& lm = t->leftmost;
        ++it;
        lm = it.node;
    }
    func_0010B550(n, t->root);
    n->val.~Val();
    func_000D6BF0(n);
    t->size--;
}
