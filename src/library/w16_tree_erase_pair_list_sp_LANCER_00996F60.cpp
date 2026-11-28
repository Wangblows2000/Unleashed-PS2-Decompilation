// Template (19 addresses: more than match_family's 10 placeholders, so instances are generated and verified
// one by one with match_function.py; @Bn@ are extra address placeholders filled by the w16 generator).
// MSL red-black tree subtree destroy for a map<u32, list<boost::shared_ptr<T> > >: value_type pair CD_00997440
// (out-of-line destructor) = {u32 key; list at +4 {size 0, header {prev, next} at +4}}. Same two-level
// recursion pattern as w8_msl_tree_strfunc_erase (level 1: getters 00997570/00997530 and ~pair called; level 2:
// destroy 00997540 and deallocate 00997520 called), written out explicitly (reconstruction device). At level 0 the
// inlined ~pair -> ~list -> erase(begin(), end()) calls every list/iterator helper out of line (the original
// inliner's depth limit): end 00997430, begin 00997420, iterator == 00997400, iterator copy 009973F0, node() 009973E0,
// unlink(first, last_prev) 009973C0, value allocator 009973B0, &*it 009973A0, value destroy 00997320, ++it 00997300, node
// allocator 009972F0, deallocate 009972E0, size reference 009972D0, iterator != 009972B0. Iterators are returned through
// a hidden pointer and passed by address (user copy constructor). Helper roles TENTATIVE (read from bodies).
// SYMBOL: func_00996F60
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
struct CD_00997440 {
    u32 first;
    W16List second;
    ~CD_00997440();
};
struct W16Node_00996F60 {
    W16Node_00996F60* left;
    W16Node_00996F60* right;
    W16Node_00996F60* parent;
    CD_00997440 value;
};
struct W16Tree_00996F60;
extern "C" void* func_00997570(W16Tree_00996F60* t);
extern "C" void* func_00997530(W16Tree_00996F60* t);
extern "C" void func_00997540(void* alloc, CD_00997440* p);
extern "C" void func_00997520(void* alloc, W16Node_00996F60* p, u32 n);
extern "C" void func_00996F60(W16Tree_00996F60* t, W16Node_00996F60* n);
extern "C" void func_00997430(W16LIt* r, W16List* l);
extern "C" void func_00997420(W16LIt* r, W16List* l);
extern "C" int func_00997400(W16LIt* a, W16LIt* b);
extern "C" W16LIt* func_009973F0(W16LIt* r, W16LIt* a);
extern "C" W16LNode* func_009973E0(W16LIt* a);
extern "C" void func_009973C0(W16LNode* f, W16LNode* l);
extern "C" void* func_009973B0(W16List* l);
extern "C" void* func_009973A0(W16LIt* a);
extern "C" void func_00997320(void* alloc, void* p);
extern "C" W16LIt* func_00997300(W16LIt* a);
extern "C" void* func_009972F0(W16List* l);
extern "C" void func_009972E0(void* alloc, W16LNode* p, u32 n);
extern "C" u32* func_009972D0(W16List* l);
extern "C" int func_009972B0(W16LIt* a, W16LIt* b);
inline void w16_erase2_00996F60(W16Tree_00996F60* t, W16Node_00996F60* n) {
    if (n->left) func_00996F60(t, n->left);
    if (n->right) func_00996F60(t, n->right);
    func_00997540(func_00997570(t), &n->value);
    func_00997520(func_00997530(t), n, 1);
}
inline void w16_erase1_00996F60(W16Tree_00996F60* t, W16Node_00996F60* n) {
    if (n->left) w16_erase2_00996F60(t, n->left);
    if (n->right) w16_erase2_00996F60(t, n->right);
    func_00997570(t);
    n->value.~CD_00997440();
    func_00997530(t);
    operator delete(n);
}
extern "C" void func_00996F60(W16Tree_00996F60* t, W16Node_00996F60* n) {
    if (n->left) w16_erase1_00996F60(t, n->left);
    if (n->right) w16_erase1_00996F60(t, n->right);
    if (&n->value) {
        if (&n->value.second) {
            if (&n->value.second) {
                if (&n->value.second) {
                    W16LIt ret;
                    W16LIt first;
                    W16LIt last;
                    func_00997430(&last, &n->value.second);
                    func_00997420(&first, &n->value.second);
                    if (func_00997400(&first, &last)) {
                        func_009973F0(&ret, &last);
                    } else {
                        W16LNode* f = func_009973E0(&first);
                        func_009973C0(f, *(W16LNode**)func_009973E0(&last));
                        while (func_009972B0(&first, &last)) {
                            void* va = func_009973B0(&n->value.second);
                            func_00997320(va, func_009973A0(&first));
                            W16LNode* x = func_009973E0(&first);
                            func_00997300(&first);
                            func_009972E0(func_009972F0(&n->value.second), x, 1);
                            --*func_009972D0(&n->value.second);
                        }
                        func_009973F0(&ret, &last);
                    }
                }
            }
        }
    }
    operator delete(n);
}
