// Family template: MSL red-black tree subtree destroy for a map<u32, V> whose value_type pair (CD_@A4@,
// out-of-line destructor) = {8-byte key; V at +8}, V a polymorphic class C_@A5@ (vtable @A5@, vptr at 0) whose
// base CD_@A6@ has an out-of-line destructor; level 0 inlines ~V (vptr store + base destructor call, not
// deleting). Node {left 0, right 4, parent 8, value 0xC}. Same two-level recursion pattern as
// w8_msl_tree_strfunc_erase, written out explicitly (reconstruction device). STRUCTURE CONFIRMED by byte
// match; class roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
void operator delete(void* p);
#ifndef DEF_W16_CD_@A6@
#define DEF_W16_CD_@A6@
struct CD_@A6@ {
    virtual ~CD_@A6@();
};
#endif
#ifndef DEF_W16_C_@A5@
#define DEF_W16_C_@A5@
struct C_@A5@ : CD_@A6@ {
    virtual ~C_@A5@() {}
};
#endif
struct CD_@A4@ {
    u32 first;
    u32 first2;
    C_@A5@ second;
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
    if (&n->value) n->value.second.C_@A5@::~C_@A5@();
    operator delete(n);
}
