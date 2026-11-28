// Template (19 addresses: more than match_family's 10 placeholders, so instances are generated and verified
// one by one with match_function.py; @Bn@ are extra address placeholders filled by the w16 generator).
// MSL red-black tree subtree destroy for a map<u32, list<boost::shared_ptr<T> > >: value_type pair CD_008E89C0
// (out-of-line destructor) = {u32 key; list at +4 {size 0, header {prev, next} at +4}}. Same two-level
// recursion pattern as w8_msl_tree_strfunc_erase (level 1: getters 008E8AF0/008E8AB0 and ~pair called; level 2:
// destroy 008E8AC0 and deallocate 008E8AA0 called), written out explicitly (reconstruction device). At level 0 the
// inlined ~pair -> ~list -> erase(begin(), end()) calls every list/iterator helper out of line (the original
// inliner's depth limit): end 008E89B0, begin 008E89A0, iterator == 008E8980, iterator copy 008E8970, node() 008E8960,
// unlink(first, last_prev) 008E8940, value allocator 008E8930, &*it 008E8920, value destroy 008E88A0, ++it 008E8880, node
// allocator 008E8870, deallocate 008E8860, size reference 008E8850, iterator != 008E8830. Iterators are returned through
// a hidden pointer and passed by address (user copy constructor). Helper roles TENTATIVE (read from bodies).
// SYMBOL: func_008E84E0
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
struct CD_008E89C0 {
    u32 first;
    W16List second;
    ~CD_008E89C0();
};
struct W16Node_008E84E0 {
    W16Node_008E84E0* left;
    W16Node_008E84E0* right;
    W16Node_008E84E0* parent;
    CD_008E89C0 value;
};
struct W16Tree_008E84E0;
extern "C" void* func_008E8AF0(W16Tree_008E84E0* t);
extern "C" void* func_008E8AB0(W16Tree_008E84E0* t);
extern "C" void func_008E8AC0(void* alloc, CD_008E89C0* p);
extern "C" void func_008E8AA0(void* alloc, W16Node_008E84E0* p, u32 n);
extern "C" void func_008E84E0(W16Tree_008E84E0* t, W16Node_008E84E0* n);
extern "C" void func_008E89B0(W16LIt* r, W16List* l);
extern "C" void func_008E89A0(W16LIt* r, W16List* l);
extern "C" int func_008E8980(W16LIt* a, W16LIt* b);
extern "C" W16LIt* func_008E8970(W16LIt* r, W16LIt* a);
extern "C" W16LNode* func_008E8960(W16LIt* a);
extern "C" void func_008E8940(W16LNode* f, W16LNode* l);
extern "C" void* func_008E8930(W16List* l);
extern "C" void* func_008E8920(W16LIt* a);
extern "C" void func_008E88A0(void* alloc, void* p);
extern "C" W16LIt* func_008E8880(W16LIt* a);
extern "C" void* func_008E8870(W16List* l);
extern "C" void func_008E8860(void* alloc, W16LNode* p, u32 n);
extern "C" u32* func_008E8850(W16List* l);
extern "C" int func_008E8830(W16LIt* a, W16LIt* b);
inline void w16_erase2_008E84E0(W16Tree_008E84E0* t, W16Node_008E84E0* n) {
    if (n->left) func_008E84E0(t, n->left);
    if (n->right) func_008E84E0(t, n->right);
    func_008E8AC0(func_008E8AF0(t), &n->value);
    func_008E8AA0(func_008E8AB0(t), n, 1);
}
inline void w16_erase1_008E84E0(W16Tree_008E84E0* t, W16Node_008E84E0* n) {
    if (n->left) w16_erase2_008E84E0(t, n->left);
    if (n->right) w16_erase2_008E84E0(t, n->right);
    func_008E8AF0(t);
    n->value.~CD_008E89C0();
    func_008E8AB0(t);
    operator delete(n);
}
extern "C" void func_008E84E0(W16Tree_008E84E0* t, W16Node_008E84E0* n) {
    if (n->left) w16_erase1_008E84E0(t, n->left);
    if (n->right) w16_erase1_008E84E0(t, n->right);
    if (&n->value) {
        if (&n->value.second) {
            if (&n->value.second) {
                if (&n->value.second) {
                    W16LIt ret;
                    W16LIt first;
                    W16LIt last;
                    func_008E89B0(&last, &n->value.second);
                    func_008E89A0(&first, &n->value.second);
                    if (func_008E8980(&first, &last)) {
                        func_008E8970(&ret, &last);
                    } else {
                        W16LNode* f = func_008E8960(&first);
                        func_008E8940(f, *(W16LNode**)func_008E8960(&last));
                        while (func_008E8830(&first, &last)) {
                            void* va = func_008E8930(&n->value.second);
                            func_008E88A0(va, func_008E8920(&first));
                            W16LNode* x = func_008E8960(&first);
                            func_008E8880(&first);
                            func_008E8860(func_008E8870(&n->value.second), x, 1);
                            --*func_008E8850(&n->value.second);
                        }
                        func_008E8970(&ret, &last);
                    }
                }
            }
        }
    }
    operator delete(n);
}
