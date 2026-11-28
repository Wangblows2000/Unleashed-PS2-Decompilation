// Template (19 addresses: more than match_family's 10 placeholders, so instances are generated and verified
// one by one with match_function.py; @Bn@ are extra address placeholders filled by the w16 generator).
// MSL red-black tree subtree destroy for a map<u32, list<boost::shared_ptr<T> > >: value_type pair CD_00994F60
// (out-of-line destructor) = {u32 key; list at +4 {size 0, header {prev, next} at +4}}. Same two-level
// recursion pattern as w8_msl_tree_strfunc_erase (level 1: getters 00995090/00995050 and ~pair called; level 2:
// destroy 00995060 and deallocate 00995040 called), written out explicitly (reconstruction device). At level 0 the
// inlined ~pair -> ~list -> erase(begin(), end()) calls every list/iterator helper out of line (the original
// inliner's depth limit): end 00994F50, begin 00994F40, iterator == 00994F20, iterator copy 00994F10, node() 00994F00,
// unlink(first, last_prev) 00994EE0, value allocator 00994ED0, &*it 00994EC0, value destroy 00994E40, ++it 00994E20, node
// allocator 00994E10, deallocate 00994E00, size reference 00994DF0, iterator != 00994DD0. Iterators are returned through
// a hidden pointer and passed by address (user copy constructor). Helper roles TENTATIVE (read from bodies).
// SYMBOL: func_00994A80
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
struct CD_00994F60 {
    u32 first;
    W16List second;
    ~CD_00994F60();
};
struct W16Node_00994A80 {
    W16Node_00994A80* left;
    W16Node_00994A80* right;
    W16Node_00994A80* parent;
    CD_00994F60 value;
};
struct W16Tree_00994A80;
extern "C" void* func_00995090(W16Tree_00994A80* t);
extern "C" void* func_00995050(W16Tree_00994A80* t);
extern "C" void func_00995060(void* alloc, CD_00994F60* p);
extern "C" void func_00995040(void* alloc, W16Node_00994A80* p, u32 n);
extern "C" void func_00994A80(W16Tree_00994A80* t, W16Node_00994A80* n);
extern "C" void func_00994F50(W16LIt* r, W16List* l);
extern "C" void func_00994F40(W16LIt* r, W16List* l);
extern "C" int func_00994F20(W16LIt* a, W16LIt* b);
extern "C" W16LIt* func_00994F10(W16LIt* r, W16LIt* a);
extern "C" W16LNode* func_00994F00(W16LIt* a);
extern "C" void func_00994EE0(W16LNode* f, W16LNode* l);
extern "C" void* func_00994ED0(W16List* l);
extern "C" void* func_00994EC0(W16LIt* a);
extern "C" void func_00994E40(void* alloc, void* p);
extern "C" W16LIt* func_00994E20(W16LIt* a);
extern "C" void* func_00994E10(W16List* l);
extern "C" void func_00994E00(void* alloc, W16LNode* p, u32 n);
extern "C" u32* func_00994DF0(W16List* l);
extern "C" int func_00994DD0(W16LIt* a, W16LIt* b);
inline void w16_erase2_00994A80(W16Tree_00994A80* t, W16Node_00994A80* n) {
    if (n->left) func_00994A80(t, n->left);
    if (n->right) func_00994A80(t, n->right);
    func_00995060(func_00995090(t), &n->value);
    func_00995040(func_00995050(t), n, 1);
}
inline void w16_erase1_00994A80(W16Tree_00994A80* t, W16Node_00994A80* n) {
    if (n->left) w16_erase2_00994A80(t, n->left);
    if (n->right) w16_erase2_00994A80(t, n->right);
    func_00995090(t);
    n->value.~CD_00994F60();
    func_00995050(t);
    operator delete(n);
}
extern "C" void func_00994A80(W16Tree_00994A80* t, W16Node_00994A80* n) {
    if (n->left) w16_erase1_00994A80(t, n->left);
    if (n->right) w16_erase1_00994A80(t, n->right);
    if (&n->value) {
        if (&n->value.second) {
            if (&n->value.second) {
                if (&n->value.second) {
                    W16LIt ret;
                    W16LIt first;
                    W16LIt last;
                    func_00994F50(&last, &n->value.second);
                    func_00994F40(&first, &n->value.second);
                    if (func_00994F20(&first, &last)) {
                        func_00994F10(&ret, &last);
                    } else {
                        W16LNode* f = func_00994F00(&first);
                        func_00994EE0(f, *(W16LNode**)func_00994F00(&last));
                        while (func_00994DD0(&first, &last)) {
                            void* va = func_00994ED0(&n->value.second);
                            func_00994E40(va, func_00994EC0(&first));
                            W16LNode* x = func_00994F00(&first);
                            func_00994E20(&first);
                            func_00994E00(func_00994E10(&n->value.second), x, 1);
                            --*func_00994DF0(&n->value.second);
                        }
                        func_00994F10(&ret, &last);
                    }
                }
            }
        }
    }
    operator delete(n);
}
