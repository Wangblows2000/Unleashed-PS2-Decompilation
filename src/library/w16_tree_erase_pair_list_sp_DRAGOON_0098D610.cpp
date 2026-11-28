// Template (19 addresses: more than match_family's 10 placeholders, so instances are generated and verified
// one by one with match_function.py; @Bn@ are extra address placeholders filled by the w16 generator).
// MSL red-black tree subtree destroy for a map<u32, list<boost::shared_ptr<T> > >: value_type pair CD_0098DAF0
// (out-of-line destructor) = {u32 key; list at +4 {size 0, header {prev, next} at +4}}. Same two-level
// recursion pattern as w8_msl_tree_strfunc_erase (level 1: getters 0098DC20/0098DBE0 and ~pair called; level 2:
// destroy 0098DBF0 and deallocate 0098DBD0 called), written out explicitly (reconstruction device). At level 0 the
// inlined ~pair -> ~list -> erase(begin(), end()) calls every list/iterator helper out of line (the original
// inliner's depth limit): end 0098DAE0, begin 0098DAD0, iterator == 0098DAB0, iterator copy 0098DAA0, node() 0098DA90,
// unlink(first, last_prev) 0098DA70, value allocator 0098DA60, &*it 0098DA50, value destroy 0098D9D0, ++it 0098D9B0, node
// allocator 0098D9A0, deallocate 0098D990, size reference 0098D980, iterator != 0098D960. Iterators are returned through
// a hidden pointer and passed by address (user copy constructor). Helper roles TENTATIVE (read from bodies).
// SYMBOL: func_0098D610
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
struct CD_0098DAF0 {
    u32 first;
    W16List second;
    ~CD_0098DAF0();
};
struct W16Node_0098D610 {
    W16Node_0098D610* left;
    W16Node_0098D610* right;
    W16Node_0098D610* parent;
    CD_0098DAF0 value;
};
struct W16Tree_0098D610;
extern "C" void* func_0098DC20(W16Tree_0098D610* t);
extern "C" void* func_0098DBE0(W16Tree_0098D610* t);
extern "C" void func_0098DBF0(void* alloc, CD_0098DAF0* p);
extern "C" void func_0098DBD0(void* alloc, W16Node_0098D610* p, u32 n);
extern "C" void func_0098D610(W16Tree_0098D610* t, W16Node_0098D610* n);
extern "C" void func_0098DAE0(W16LIt* r, W16List* l);
extern "C" void func_0098DAD0(W16LIt* r, W16List* l);
extern "C" int func_0098DAB0(W16LIt* a, W16LIt* b);
extern "C" W16LIt* func_0098DAA0(W16LIt* r, W16LIt* a);
extern "C" W16LNode* func_0098DA90(W16LIt* a);
extern "C" void func_0098DA70(W16LNode* f, W16LNode* l);
extern "C" void* func_0098DA60(W16List* l);
extern "C" void* func_0098DA50(W16LIt* a);
extern "C" void func_0098D9D0(void* alloc, void* p);
extern "C" W16LIt* func_0098D9B0(W16LIt* a);
extern "C" void* func_0098D9A0(W16List* l);
extern "C" void func_0098D990(void* alloc, W16LNode* p, u32 n);
extern "C" u32* func_0098D980(W16List* l);
extern "C" int func_0098D960(W16LIt* a, W16LIt* b);
inline void w16_erase2_0098D610(W16Tree_0098D610* t, W16Node_0098D610* n) {
    if (n->left) func_0098D610(t, n->left);
    if (n->right) func_0098D610(t, n->right);
    func_0098DBF0(func_0098DC20(t), &n->value);
    func_0098DBD0(func_0098DBE0(t), n, 1);
}
inline void w16_erase1_0098D610(W16Tree_0098D610* t, W16Node_0098D610* n) {
    if (n->left) w16_erase2_0098D610(t, n->left);
    if (n->right) w16_erase2_0098D610(t, n->right);
    func_0098DC20(t);
    n->value.~CD_0098DAF0();
    func_0098DBE0(t);
    operator delete(n);
}
extern "C" void func_0098D610(W16Tree_0098D610* t, W16Node_0098D610* n) {
    if (n->left) w16_erase1_0098D610(t, n->left);
    if (n->right) w16_erase1_0098D610(t, n->right);
    if (&n->value) {
        if (&n->value.second) {
            if (&n->value.second) {
                if (&n->value.second) {
                    W16LIt ret;
                    W16LIt first;
                    W16LIt last;
                    func_0098DAE0(&last, &n->value.second);
                    func_0098DAD0(&first, &n->value.second);
                    if (func_0098DAB0(&first, &last)) {
                        func_0098DAA0(&ret, &last);
                    } else {
                        W16LNode* f = func_0098DA90(&first);
                        func_0098DA70(f, *(W16LNode**)func_0098DA90(&last));
                        while (func_0098D960(&first, &last)) {
                            void* va = func_0098DA60(&n->value.second);
                            func_0098D9D0(va, func_0098DA50(&first));
                            W16LNode* x = func_0098DA90(&first);
                            func_0098D9B0(&first);
                            func_0098D990(func_0098D9A0(&n->value.second), x, 1);
                            --*func_0098D980(&n->value.second);
                        }
                        func_0098DAA0(&ret, &last);
                    }
                }
            }
        }
    }
    operator delete(n);
}
