// Template (19 addresses: more than match_family's 10 placeholders, so instances are generated and verified
// one by one with match_function.py; @Bn@ are extra address placeholders filled by the w16 generator).
// MSL red-black tree subtree destroy for a map<u32, list<boost::shared_ptr<T> > >: value_type pair CD_0098FF20
// (out-of-line destructor) = {u32 key; list at +4 {size 0, header {prev, next} at +4}}. Same two-level
// recursion pattern as w8_msl_tree_strfunc_erase (level 1: getters 00990050/00990010 and ~pair called; level 2:
// destroy 00990020 and deallocate 00990000 called), written out explicitly (reconstruction device). At level 0 the
// inlined ~pair -> ~list -> erase(begin(), end()) calls every list/iterator helper out of line (the original
// inliner's depth limit): end 0098FF10, begin 0098FF00, iterator == 0098FEE0, iterator copy 0098FED0, node() 0098FEC0,
// unlink(first, last_prev) 0098FEA0, value allocator 0098FE90, &*it 0098FE80, value destroy 0098FE00, ++it 0098FDE0, node
// allocator 0098FDD0, deallocate 0098FDC0, size reference 0098FDB0, iterator != 0098FD90. Iterators are returned through
// a hidden pointer and passed by address (user copy constructor). Helper roles TENTATIVE (read from bodies).
// SYMBOL: func_0098FA40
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
struct CD_0098FF20 {
    u32 first;
    W16List second;
    ~CD_0098FF20();
};
struct W16Node_0098FA40 {
    W16Node_0098FA40* left;
    W16Node_0098FA40* right;
    W16Node_0098FA40* parent;
    CD_0098FF20 value;
};
struct W16Tree_0098FA40;
extern "C" void* func_00990050(W16Tree_0098FA40* t);
extern "C" void* func_00990010(W16Tree_0098FA40* t);
extern "C" void func_00990020(void* alloc, CD_0098FF20* p);
extern "C" void func_00990000(void* alloc, W16Node_0098FA40* p, u32 n);
extern "C" void func_0098FA40(W16Tree_0098FA40* t, W16Node_0098FA40* n);
extern "C" void func_0098FF10(W16LIt* r, W16List* l);
extern "C" void func_0098FF00(W16LIt* r, W16List* l);
extern "C" int func_0098FEE0(W16LIt* a, W16LIt* b);
extern "C" W16LIt* func_0098FED0(W16LIt* r, W16LIt* a);
extern "C" W16LNode* func_0098FEC0(W16LIt* a);
extern "C" void func_0098FEA0(W16LNode* f, W16LNode* l);
extern "C" void* func_0098FE90(W16List* l);
extern "C" void* func_0098FE80(W16LIt* a);
extern "C" void func_0098FE00(void* alloc, void* p);
extern "C" W16LIt* func_0098FDE0(W16LIt* a);
extern "C" void* func_0098FDD0(W16List* l);
extern "C" void func_0098FDC0(void* alloc, W16LNode* p, u32 n);
extern "C" u32* func_0098FDB0(W16List* l);
extern "C" int func_0098FD90(W16LIt* a, W16LIt* b);
inline void w16_erase2_0098FA40(W16Tree_0098FA40* t, W16Node_0098FA40* n) {
    if (n->left) func_0098FA40(t, n->left);
    if (n->right) func_0098FA40(t, n->right);
    func_00990020(func_00990050(t), &n->value);
    func_00990000(func_00990010(t), n, 1);
}
inline void w16_erase1_0098FA40(W16Tree_0098FA40* t, W16Node_0098FA40* n) {
    if (n->left) w16_erase2_0098FA40(t, n->left);
    if (n->right) w16_erase2_0098FA40(t, n->right);
    func_00990050(t);
    n->value.~CD_0098FF20();
    func_00990010(t);
    operator delete(n);
}
extern "C" void func_0098FA40(W16Tree_0098FA40* t, W16Node_0098FA40* n) {
    if (n->left) w16_erase1_0098FA40(t, n->left);
    if (n->right) w16_erase1_0098FA40(t, n->right);
    if (&n->value) {
        if (&n->value.second) {
            if (&n->value.second) {
                if (&n->value.second) {
                    W16LIt ret;
                    W16LIt first;
                    W16LIt last;
                    func_0098FF10(&last, &n->value.second);
                    func_0098FF00(&first, &n->value.second);
                    if (func_0098FEE0(&first, &last)) {
                        func_0098FED0(&ret, &last);
                    } else {
                        W16LNode* f = func_0098FEC0(&first);
                        func_0098FEA0(f, *(W16LNode**)func_0098FEC0(&last));
                        while (func_0098FD90(&first, &last)) {
                            void* va = func_0098FE90(&n->value.second);
                            func_0098FE00(va, func_0098FE80(&first));
                            W16LNode* x = func_0098FEC0(&first);
                            func_0098FDE0(&first);
                            func_0098FDC0(func_0098FDD0(&n->value.second), x, 1);
                            --*func_0098FDB0(&n->value.second);
                        }
                        func_0098FED0(&ret, &last);
                    }
                }
            }
        }
    }
    operator delete(n);
}
