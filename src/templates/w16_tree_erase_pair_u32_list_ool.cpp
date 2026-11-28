// Family template: MSL red-black tree subtree destroy (erase(x) { erase(x->left); erase(x->right);
// value_alloc().destroy(&x->value); node_alloc().deallocate(x, 1); }, node {left 0, right 4, parent 8, value 0xC})
// for a map<u32, list<T> >: pair = {u32 key; list at +4 {size, header {prev, next}}}; level 0 inlines ~list = erase(begin(), end()) (written out: three nested `this` checks of the inlined list destructor chain) with the out-of-line list erase(first, last) @A5@ (iterators with a user copy constructor, passed by address);
// value_type pair CD_@A4@ has an out-of-line destructor. Same two-level recursion pattern as
// w8_msl_tree_strfunc_erase (level 1: getters @A0@/@A2@ and ~pair called; level 2: destroy @A1@ and deallocate
// @A3@ called, recursion calls itself), written out explicitly (reconstruction device). Level 0 inlines ~pair:
// `if (&value)` around explicit member destructor calls (each inlined destructor adds its own `this` check).
// STRUCTURE CONFIRMED by byte match; value types TENTATIVE (read from the code).
// SYMBOL: func_@SELF@
#include "common.h"
void operator delete(void* p);
#ifndef DEF_W16_LIST_OOL
#define DEF_W16_LIST_OOL
struct W16LNode2;
struct W16LIt2 {
    W16LNode2* node;
    W16LIt2(W16LNode2* n) : node(n) {}
    W16LIt2(const W16LIt2& o) : node(o.node) {}
};
struct W16LNode2 {
    W16LNode2* prev;
    W16LNode2* next;
};
#endif
struct W16List_@A5@;
extern "C" W16LIt2 func_@A5@(W16List_@A5@* l, W16LIt2 first, W16LIt2 last);
struct W16List_@A5@ {
    u32 size;
    W16LNode2 header;
};
struct CD_@A4@ {
    u32 first;
    W16List_@A5@ second;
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
        if (&n->value.second) {
            if (&n->value.second) {
                if (&n->value.second) {
                    func_@A5@(&n->value.second, W16LIt2(n->value.second.header.next), W16LIt2(&n->value.second.header));
                }
            }
        }
    }
    operator delete(n);
}
