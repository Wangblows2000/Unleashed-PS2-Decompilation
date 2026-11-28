// Template (19 addresses: more than match_family's 10 placeholders, so instances are generated and verified
// one by one with match_function.py; @Bn@ are extra address placeholders filled by the w16 generator).
// MSL red-black tree subtree destroy for a map<u32, list<boost::shared_ptr<T> > >: value_type pair CD_00989C70
// (out-of-line destructor) = {u32 key; list at +4 {size 0, header {prev, next} at +4}}. Same two-level
// recursion pattern as w8_msl_tree_strfunc_erase (level 1: getters 00989DA0/00989D60 and ~pair called; level 2:
// destroy 00989D70 and deallocate 00989D50 called), written out explicitly (reconstruction device). At level 0 the
// inlined ~pair -> ~list -> erase(begin(), end()) calls every list/iterator helper out of line (the original
// inliner's depth limit): end 00989C60, begin 00989C50, iterator == 00989C30, iterator copy 00989C20, node() 00989C10,
// unlink(first, last_prev) 00989BF0, value allocator 00989BE0, &*it 00989BD0, value destroy 00989B50, ++it 00989B30, node
// allocator 00989B20, deallocate 00989B10, size reference 00989B00, iterator != 00989AE0. Iterators are returned through
// a hidden pointer and passed by address (user copy constructor). Helper roles TENTATIVE (read from bodies).
// SYMBOL: func_00989790
#include "common.h"
void operator delete(void* p);
struct W16LNode;
struct W16LIt {
    W16LNode* node;
};
struct W16List {
    u32 size;
    W16LNode* prev;
    W16LNode* next;
};
struct CD_00989C70 {
    u32 first;
    W16List second;
    ~CD_00989C70();
};
struct W16Node_00989790 {
    W16Node_00989790* left;
    W16Node_00989790* right;
    W16Node_00989790* parent;
    CD_00989C70 value;
};
struct W16Tree_00989790;
extern "C" void* func_00989DA0(W16Tree_00989790* t);
extern "C" void* func_00989D60(W16Tree_00989790* t);
extern "C" void func_00989D70(void* alloc, CD_00989C70* p);
extern "C" void func_00989D50(void* alloc, W16Node_00989790* p, u32 n);
extern "C" void func_00989790(W16Tree_00989790* t, W16Node_00989790* n);
extern "C" void func_00989C60(W16LIt* r, W16List* l);
extern "C" void func_00989C50(W16LIt* r, W16List* l);
extern "C" int func_00989C30(W16LIt* a, W16LIt* b);
extern "C" W16LIt* func_00989C20(W16LIt* r, W16LIt* a);
extern "C" W16LNode* func_00989C10(W16LIt* a);
extern "C" void func_00989BF0(W16LNode* f, W16LNode* l);
extern "C" void* func_00989BE0(W16List* l);
extern "C" void* func_00989BD0(W16LIt* a);
extern "C" void func_00989B50(void* alloc, void* p);
extern "C" W16LIt* func_00989B30(W16LIt* a);
extern "C" void* func_00989B20(W16List* l);
extern "C" void func_00989B10(void* alloc, W16LNode* p, u32 n);
extern "C" u32* func_00989B00(W16List* l);
extern "C" int func_00989AE0(W16LIt* a, W16LIt* b);
inline void w16_erase2_00989790(W16Tree_00989790* t, W16Node_00989790* n) {
    if (n->left) func_00989790(t, n->left);
    if (n->right) func_00989790(t, n->right);
    func_00989D70(func_00989DA0(t), &n->value);
    func_00989D50(func_00989D60(t), n, 1);
}
inline void w16_erase1_00989790(W16Tree_00989790* t, W16Node_00989790* n) {
    if (n->left) w16_erase2_00989790(t, n->left);
    if (n->right) w16_erase2_00989790(t, n->right);
    func_00989DA0(t);
    n->value.~CD_00989C70();
    func_00989D60(t);
    operator delete(n);
}
extern "C" void func_00989790(W16Tree_00989790* t, W16Node_00989790* n) {
    if (n->left) w16_erase1_00989790(t, n->left);
    if (n->right) w16_erase1_00989790(t, n->right);
    if (&n->value) {
        if (&n->value.second) {
            if (&n->value.second) {
                if (&n->value.second) {
                    W16LIt ret;
                    W16LIt first;
                    W16LIt last;
                    func_00989C60(&last, &n->value.second);
                    func_00989C50(&first, &n->value.second);
                    if (func_00989C30(&first, &last)) {
                        func_00989C20(&ret, &last);
                    } else {
                        W16LNode* f = func_00989C10(&first);
                        func_00989BF0(f, *(W16LNode**)func_00989C10(&last));
                        while (func_00989AE0(&first, &last)) {
                            void* va = func_00989BE0(&n->value.second);
                            func_00989B50(va, func_00989BD0(&first));
                            W16LNode* x = func_00989C10(&first);
                            func_00989B30(&first);
                            func_00989B10(func_00989B20(&n->value.second), x, 1);
                            --*func_00989B00(&n->value.second);
                        }
                        func_00989C20(&ret, &last);
                    }
                }
            }
        }
    }
    operator delete(n);
}
