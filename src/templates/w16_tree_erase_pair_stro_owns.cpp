// Family template: MSL red-black tree subtree destroy (erase(x) { erase(x->left); erase(x->right);
// value_alloc().destroy(&x->value); node_alloc().deallocate(x, 1); }, node {left 0, right 4, parent 8, value 0xC})
// for a map<string, S owner>: pair = {MSL string at 0 whose destructor calls out-of-line accessors @A5@/@A6@/@A7@ (each returns its argument) before freeing the long buffer; owning pointer at +0xC to S = {word; shared_ptr a at +4; shared_ptr b at +0xC} with the shared_count destructor CD_@A8@ out of line};
// value_type pair CD_@A4@ has an out-of-line destructor. Same two-level recursion pattern as
// w8_msl_tree_strfunc_erase (level 1: getters @A0@/@A2@ and ~pair called; level 2: destroy @A1@ and deallocate
// @A3@ called, recursion calls itself), written out explicitly (reconstruction device). Level 0 inlines ~pair:
// `if (&value)` around explicit member destructor calls (each inlined destructor adds its own `this` check).
// STRUCTURE CONFIRMED by byte match; value types TENTATIVE (read from the code).
// SYMBOL: func_@SELF@
#include "common.h"
void operator delete(void* p);
struct CD_@A8@ {
    void* pi_;
    ~CD_@A8@();
};
struct W16SpO_@A8@ {
    void* px;
    CD_@A8@ pn;
};
struct W16S_@A8@ {
    u32 unk0;
    W16SpO_@A8@ a;
    W16SpO_@A8@ b;
};
struct W16OwnS_@A8@ {
    W16S_@A8@* p;
    ~W16OwnS_@A8@() {
        delete p;
    }
};
struct W16StrO_@A5@ {
    u32 w0;
    u32 w4;
    char* data;
};
extern "C" void* func_@A5@(W16StrO_@A5@* s);
extern "C" W16StrO_@A5@* func_@A6@(W16StrO_@A5@* s);
extern "C" void* func_@A7@(W16StrO_@A5@* s);
inline void w16_str_dtor_@A5@(W16StrO_@A5@* s) {
    if (s->w0 & 1) {
        func_@A5@(s);
        char* d = func_@A6@(s)->data;
        func_@A7@(s);
        operator delete(d);
    }
}
struct CD_@A4@ {
    W16StrO_@A5@ first;
    W16OwnS_@A8@ second;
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
        n->value.second.~W16OwnS_@A8@();
        if (&n->value.first) w16_str_dtor_@A5@(&n->value.first);
    }
    operator delete(n);
}
