// Family template: red-black tree "insert node at" (MSL __tree TENTATIVE): length check
// (`size > 0xFFFFFFFE` -> fprintf(stderr, D_@A3@); abort()), node = operator new(0x10) (null -> fprintf(stderr,
// D_@A4@); abort()), placement-copy of a 4-byte value to node + 0xC, links cleared, parent pointer stored with
// the colour bit (bit 0) kept, child link chosen by `comp`, ++size, rebalance func_@A6@(node, root), and the
// tree word at +N0 (0x8 or 0xC) updated when `leftmost`. stderr = (*D_@A0@)->+0xC (newlib _impure_ptr layout, TENTATIVE);
// func_@A1@ = fprintf, func_@A2@ = abort, func_@A5@ = operator new (by call pattern, TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_TREE_NODE_V4
#define DEF_W12_TREE_NODE_V4
#ifndef DEF_W12_PLACEMENT_NEW
#define DEF_W12_PLACEMENT_NEW
inline void* operator new(unsigned int, void* p) { return p; }
#endif
struct W12V4 { u32 a; W12V4(const W12V4& o) : a(o.a) {} };
struct W12V4Node {
    W12V4Node* left;
    W12V4Node* right;
    u32 parent_color;
    W12V4 v;
};
struct W12V4Tree {
    u32 size;
    W12V4Node header;
};
struct W12Reent { u32 unk0[3]; void* err; };
#endif
extern "C" W12Reent* D_@A0@[];
extern "C" s32 func_@A1@(void* f, const char* fmt, ...);
extern "C" void func_@A2@(void);
extern "C" char D_@A3@[];
extern "C" char D_@A4@[];
extern "C" void* func_@A5@(u32 n);
extern "C" void func_@A6@(W12V4Node* n, W12V4Node* root);
extern "C" W12V4Node* func_@SELF@(W12V4Tree* t, W12V4Node* parent, bool comp, bool leftmost, const W12V4& v) {
    if (t->size > 0xFFFFFFFEu) {
        func_@A1@(D_@A0@[0]->err, D_@A3@);
        func_@A2@();
    }
    W12V4Node* n = (W12V4Node*)func_@A5@(sizeof(W12V4Node));
    if (n == 0) {
        func_@A1@(D_@A0@[0]->err, D_@A4@);
        func_@A2@();
    }
    new (&n->v) W12V4(v);
    n->right = 0;
    n->left = 0;
    n->parent_color = (u32)parent | (n->parent_color & 1);
    if (comp) parent->left = n;
    else parent->right = n;
    t->size++;
    func_@A6@(n, t->header.left);
    if (leftmost) *(void**)((u8*)t + @N0@) = n;
    return n;
}
