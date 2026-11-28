// Family template: MSL red-black tree subtree destroy (erase(x) { erase(x->left); erase(x->right);
// value_alloc().destroy(&x->value); node_alloc().deallocate(x, 1); }) for a tree whose value type is a 16-byte
// POD with a trivial destructor; node {left 0, right 4, parent 8, word, value at +0x10}. Same two-level
// recursion pattern as w8_msl_tree_strfunc_erase written out explicitly (level 1: value/node allocator getters
// @A0@/@A2@ called for their (discarded) results, operator delete inline; level 2: destroy @A1@ and deallocate
// @A3@ called). STRUCTURE CONFIRMED by byte match; value type TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
void operator delete(void* p);
struct W16Pod16_@SELF@ {
    u32 unk[4];
};
struct W16Node_@SELF@ {
    W16Node_@SELF@* left;
    W16Node_@SELF@* right;
    W16Node_@SELF@* parent;
    u32 color;
    W16Pod16_@SELF@ value;
};
struct W16Tree_@SELF@;
extern "C" void* func_@A0@(W16Tree_@SELF@* t);
extern "C" void* func_@A2@(W16Tree_@SELF@* t);
extern "C" void func_@A1@(void* alloc, W16Pod16_@SELF@* p);
extern "C" void func_@A3@(void* alloc, W16Node_@SELF@* p, u32 n);
extern "C" void func_@SELF@(W16Tree_@SELF@* t, W16Node_@SELF@* n);

inline void w16_erase2_@SELF@(W16Tree_@SELF@* t, W16Node_@SELF@* n) {
    if (n->left) func_@SELF@(t, n->left);
    if (n->right) func_@SELF@(t, n->right);
    func_@A1@(func_@A0@(t), &n->value);
    func_@A3@(func_@A2@(t), n, 1);
}
inline void w16_erase1_@SELF@(W16Tree_@SELF@* t, W16Node_@SELF@* n) {
    if (n->left) w16_erase2_@SELF@(t, n->left);
    if (n->right) w16_erase2_@SELF@(t, n->right);
    func_@A0@(t);
    func_@A2@(t);
    operator delete(n);
}
extern "C" void func_@SELF@(W16Tree_@SELF@* t, W16Node_@SELF@* n) {
    if (n->left) w16_erase1_@SELF@(t, n->left);
    if (n->right) w16_erase1_@SELF@(t, n->right);
    operator delete(n);
}
