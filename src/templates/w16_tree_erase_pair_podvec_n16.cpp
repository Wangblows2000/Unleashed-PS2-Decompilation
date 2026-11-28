// Family template: MSL red-black tree subtree destroy (erase(x) { erase(x->left); erase(x->right);
// value_alloc().destroy(&x->value); node_alloc().deallocate(x, 1); }, node {left 0, right 4, parent 8, value 0x10})
// for a map<K, V> with node value at +0x10 (node {left, right, parent, word}); K = 16-byte POD; V = {16-byte POD; polymorphic C_@A5@ {3 words; vptr at +0xC; inline empty virtual destructor} at +0x10}:
// value_type pair CD_@A4@ has an out-of-line destructor. Same two-level recursion pattern as
// w8_msl_tree_strfunc_erase (level 1: getters @A0@/@A2@ and ~pair called; level 2: destroy @A1@ and deallocate
// @A3@ called, recursion calls itself), written out explicitly (reconstruction device). Level 0 inlines ~pair:
// `if (&value)` around explicit member destructor calls (each inlined destructor adds its own `this` check).
// STRUCTURE CONFIRMED by byte match; value types TENTATIVE (read from the code).
// SYMBOL: func_@SELF@
#include "common.h"
void operator delete(void* p);
#ifndef DEF_W16_C_@A5@
#define DEF_W16_C_@A5@
struct C_@A5@ {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    virtual ~C_@A5@() {}
};
#endif
#ifndef DEF_W16_HOLD_@A5@
#define DEF_W16_HOLD_@A5@
struct W16Hold_@A5@ {
    u32 unk0[4];
    C_@A5@ obj;
};
#endif
struct CD_@A4@ {
    u32 first[4];
    W16Hold_@A5@ second;
    ~CD_@A4@();
};
struct W16Node_@SELF@ {
    W16Node_@SELF@* left;
    W16Node_@SELF@* right;
    W16Node_@SELF@* parent;
    u32 color;
    CD_@A4@ value;
};
struct W16Tree_@SELF@;
extern "C" void* func_@A0@(W16Tree_@SELF@* t);
extern "C" void* func_@A2@(W16Tree_@SELF@* t);
extern "C" void func_@A1@(void* alloc, CD_@A4@* p);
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
    n->value.~CD_@A4@();
    func_@A2@(t);
    operator delete(n);
}
extern "C" void func_@SELF@(W16Tree_@SELF@* t, W16Node_@SELF@* n) {
    if (n->left) w16_erase1_@SELF@(t, n->left);
    if (n->right) w16_erase1_@SELF@(t, n->right);
    if (&n->value) n->value.second.~W16Hold_@A5@();
    operator delete(n);
}
