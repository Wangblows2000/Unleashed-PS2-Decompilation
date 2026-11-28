// Family template: MSL red-black tree subtree destroy for a map<string, P*-owner> whose value_type pair
// (CD_@A4@, out-of-line destructor) holds an MSL string at 0 {flags/long bit 0, size, data at +8} and an owning
// pointer at +0xC to a class with a virtual destructor (deleted through vtable slot 0, `delete p`).
// erase(x) { erase(x->left); erase(x->right); value_alloc().destroy(&x->value); node_alloc().deallocate(x, 1); }
// with node {left 0, right 4, parent 8, value 0xC}. Same two-level inline pattern as w8_msl_tree_strfunc_erase
// (level 0: all inline; level 1: getters @A0@/@A2@ and ~pair @A4@ called, deallocate inline; level 2: getters,
// destroy @A1@ and deallocate @A3@ called, recursion calls itself), written out explicitly (reconstruction
// device). Level 0: `if (&value)` around explicit member destructor calls; each inlined member destructor adds its
// own `this` null check (0x18, 0xC) as in the original. STRUCTURE CONFIRMED by
// byte match; owner type of the pointer TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
void operator delete(void* p);
#ifndef DEF_W16_STR_OWNPTR
#define DEF_W16_STR_OWNPTR
struct W16Str {
    u32 w0;
    u32 w4;
    char* data;
    ~W16Str() {
        if (w0 & 1) operator delete(data);
    }
};
struct W16Poly {
    virtual ~W16Poly();
};
struct W16Own {
    W16Poly* p;
    ~W16Own() {
        delete p;
    }
};
#endif
struct CD_@A4@ {
    W16Str first;
    W16Own second;
    ~CD_@A4@();
};
struct W16Node_@SELF@ {
    W16Node_@SELF@* left;
    W16Node_@SELF@* right;
    W16Node_@SELF@* parent;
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
    if (&n->value) {
        n->value.second.~W16Own();
        n->value.first.~W16Str();
    }
    operator delete(n);
}
