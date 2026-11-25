// Family template: MSL red-black tree subtree destroy for a map<string, boost::function<...> > (value_type pair
// CD_@A4@ with out-of-line destructor: MSL string at 0 {flags/long bit 0, size, data at +8}, boost::function at +0xC
// {vtable whose first word is the manager, functor at +4}; ~function = clear(): manager(&f, &f, destroy=1), vtable = 0): erase(x) { erase(x->left); erase(x->right);
// value_alloc().destroy(&x->value); node_alloc().deallocate(x, 1); } with node {left 0, right 4, parent 8, value 0xC}.
// The original inlines the recursion exactly two levels with helpers inlined to different depths (level 0: all
// inline; level 1: getters @A0@/@A2@ and ~pair called, destroy/deallocate inline; level 2: getters, destroy @A1@ and
// deallocate @A3@ called, recursion calls itself). -inline level=8 recurses 8 deep; #pragma inline_depth(2)
// reproduces levels 1-2 exactly but stops inlining the level-0 ~pair chain (X-log: w8 tree experiment). This
// template therefore writes the two levels out explicitly (w8_erase1/w8_erase2 inline helpers). STRUCTURE
// CONFIRMED by byte match; the explicit unrolling is a reconstruction device, not the original source form.
// SYMBOL: func_@SELF@
#include "common.h"
void operator delete(void* p);
#ifndef DEF_W8_STRFUNC
#define DEF_W8_STRFUNC
struct W8Str2 {
    u32 w0;
    u32 w4;
    char* data;
    ~W8Str2() {
        if (w0 & 1) operator delete(data);
    }
};
struct W8FnVtable {
    void (*manager)(void* in, void* out, s32 op);
};
struct W8Function {
    W8FnVtable* vtable;
    u32 functor;
    ~W8Function() {
        if (vtable) {
            if (vtable->manager) vtable->manager(&functor, &functor, 1);
            vtable = 0;
        }
    }
};
#endif
struct CD_@A4@ {
    W8Str2 first;
    W8Function second;
    ~CD_@A4@();
};
struct W8Node_@SELF@ {
    W8Node_@SELF@* left;
    W8Node_@SELF@* right;
    W8Node_@SELF@* parent;
    CD_@A4@ value;
};
struct W8Tree_@SELF@;
extern "C" void* func_@A0@(W8Tree_@SELF@* t);
extern "C" void* func_@A2@(W8Tree_@SELF@* t);
extern "C" void func_@A1@(void* alloc, CD_@A4@* p);
extern "C" void func_@A3@(void* alloc, W8Node_@SELF@* p, u32 n);
extern "C" void func_@SELF@(W8Tree_@SELF@* t, W8Node_@SELF@* n);
inline void w8_erase2_@SELF@(W8Tree_@SELF@* t, W8Node_@SELF@* n) {
    if (n->left) func_@SELF@(t, n->left);
    if (n->right) func_@SELF@(t, n->right);
    func_@A1@(func_@A0@(t), &n->value);
    func_@A3@(func_@A2@(t), n, 1);
}
inline void w8_erase1_@SELF@(W8Tree_@SELF@* t, W8Node_@SELF@* n) {
    if (n->left) w8_erase2_@SELF@(t, n->left);
    if (n->right) w8_erase2_@SELF@(t, n->right);
    func_@A0@(t);
    n->value.~CD_@A4@();
    func_@A2@(t);
    operator delete(n);
}
extern "C" void func_@SELF@(W8Tree_@SELF@* t, W8Node_@SELF@* n) {
    if (n->left) w8_erase1_@SELF@(t, n->left);
    if (n->right) w8_erase1_@SELF@(t, n->right);
    if (&n->value) {
        n->value.second.~W8Function();
        n->value.first.~W8Str2();
    }
    operator delete(n);
}
