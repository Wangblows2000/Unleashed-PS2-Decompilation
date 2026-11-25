// Family template: red-black tree "insert node at" (MSL __tree TENTATIVE): length check
// (`size > 0xFFFFFFFE` -> fprintf(stderr, D_@A3@); abort()), node = operator new(@N1@) (null -> fprintf(stderr,
// D_@A4@); abort()), value (@N0@ bytes) at node + 0xC built by the out-of-line placement new func_@A7@
// (returns its second argument) and the out-of-line copy constructor func_@A8@, links cleared, parent pointer stored with
// the colour bit (bit 0) kept, child link chosen by `comp`, ++size, rebalance func_@A6@(node, root), and the
// header's +0xC link updated when `leftmost`. stderr = (*D_@A0@)->+0xC (newlib _impure_ptr layout, TENTATIVE);
// func_@A1@ = fprintf, func_@A2@ = abort, func_@A5@ = operator new (by call pattern, TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_TREE_NODE_VX
#define DEF_W12_TREE_NODE_VX
struct W12VX { u8 unk0[@N0@]; };
struct W12VXNode {
    W12VXNode* left;
    W12VXNode* right;
    u32 parent_color;
    W12VX v;
};
struct W12VXTree {
    u32 size;
    W12VXNode header;
};
struct W12Reent { u32 unk0[3]; void* err; };
#endif
extern "C" W12Reent* D_@A0@[];
extern "C" s32 func_@A1@(void* f, const char* fmt, ...);
extern "C" void func_@A2@(void);
extern "C" char D_@A3@[];
extern "C" char D_@A4@[];
extern "C" void* func_@A5@(u32 n);
extern "C" void* func_@A7@(u32 size, void* where);
extern "C" void func_@A8@(void* self, const W12VX& v);
extern "C" void func_@A6@(W12VXNode* n, W12VXNode* root);
extern "C" W12VXNode* func_@SELF@(W12VXTree* t, W12VXNode* parent, bool comp, bool leftmost, const W12VX& v) {
    if (t->size > 0xFFFFFFFEu) {
        func_@A1@(D_@A0@[0]->err, D_@A3@);
        func_@A2@();
    }
    W12VXNode* n = (W12VXNode*)func_@A5@(@N1@);
    if (n == 0) {
        func_@A1@(D_@A0@[0]->err, D_@A4@);
        func_@A2@();
    }
    void* p = func_@A7@(@N0@, &n->v);
    if (p) func_@A8@(p, v);
    n->right = 0;
    n->left = 0;
    n->parent_color = (u32)parent | (n->parent_color & 1);
    if (comp) parent->left = n;
    else parent->right = n;
    t->size++;
    func_@A6@(n, t->header.left);
    if (leftmost) t->header.parent_color = (u32)n;
    return n;
}
