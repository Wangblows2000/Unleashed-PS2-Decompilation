// Template (19 addresses: more than match_family's 10 placeholders, so instances are generated and verified
// one by one with match_function.py; @Bn@ are extra address placeholders filled by the w16 generator).
// MSL red-black tree subtree destroy for a map<u32, list<boost::shared_ptr<T> > >: value_type pair CD_000FA4B0
// (out-of-line destructor) = {u32 key; list at +4 {size 0, header {prev, next} at +4}}. Same two-level
// recursion pattern as w8_msl_tree_strfunc_erase (level 1: getters 000FA5E0/000FA5A0 and ~pair called; level 2:
// destroy 000FA5B0 and deallocate 000FA590 called), written out explicitly (reconstruction device). At level 0 the
// inlined ~pair -> ~list -> erase(begin(), end()) calls every list/iterator helper out of line (the original
// inliner's depth limit): end 000FA4A0, begin 000FA490, iterator == 000FA470, iterator copy 000FA460, node() 000FA450,
// unlink(first, last_prev) 000FA430, value allocator 000FA420, &*it 000FA410, value destroy 000FA390, ++it 000FA370, node
// allocator 000FA360, deallocate 000FA350, size reference 000FA340, iterator != 000FA320. Iterators are returned through
// a hidden pointer and passed by address (user copy constructor). Helper roles TENTATIVE (read from bodies).
// SYMBOL: func_000F9FD0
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
struct CD_000FA4B0 {
    u32 first;
    W16List second;
    ~CD_000FA4B0();
};
struct W16Node_000F9FD0 {
    W16Node_000F9FD0* left;
    W16Node_000F9FD0* right;
    W16Node_000F9FD0* parent;
    CD_000FA4B0 value;
};
struct W16Tree_000F9FD0;
extern "C" void* func_000FA5E0(W16Tree_000F9FD0* t);
extern "C" void* func_000FA5A0(W16Tree_000F9FD0* t);
extern "C" void func_000FA5B0(void* alloc, CD_000FA4B0* p);
extern "C" void func_000FA590(void* alloc, W16Node_000F9FD0* p, u32 n);
extern "C" void func_000F9FD0(W16Tree_000F9FD0* t, W16Node_000F9FD0* n);
extern "C" void func_000FA4A0(W16LIt* r, W16List* l);
extern "C" void func_000FA490(W16LIt* r, W16List* l);
extern "C" int func_000FA470(W16LIt* a, W16LIt* b);
extern "C" W16LIt* func_000FA460(W16LIt* r, W16LIt* a);
extern "C" W16LNode* func_000FA450(W16LIt* a);
extern "C" void func_000FA430(W16LNode* f, W16LNode* l);
extern "C" void* func_000FA420(W16List* l);
extern "C" void* func_000FA410(W16LIt* a);
extern "C" void func_000FA390(void* alloc, void* p);
extern "C" W16LIt* func_000FA370(W16LIt* a);
extern "C" void* func_000FA360(W16List* l);
extern "C" void func_000FA350(void* alloc, W16LNode* p, u32 n);
extern "C" u32* func_000FA340(W16List* l);
extern "C" int func_000FA320(W16LIt* a, W16LIt* b);
inline void w16_erase2_000F9FD0(W16Tree_000F9FD0* t, W16Node_000F9FD0* n) {
    if (n->left) func_000F9FD0(t, n->left);
    if (n->right) func_000F9FD0(t, n->right);
    func_000FA5B0(func_000FA5E0(t), &n->value);
    func_000FA590(func_000FA5A0(t), n, 1);
}
inline void w16_erase1_000F9FD0(W16Tree_000F9FD0* t, W16Node_000F9FD0* n) {
    if (n->left) w16_erase2_000F9FD0(t, n->left);
    if (n->right) w16_erase2_000F9FD0(t, n->right);
    func_000FA5E0(t);
    n->value.~CD_000FA4B0();
    func_000FA5A0(t);
    operator delete(n);
}
extern "C" void func_000F9FD0(W16Tree_000F9FD0* t, W16Node_000F9FD0* n) {
    if (n->left) w16_erase1_000F9FD0(t, n->left);
    if (n->right) w16_erase1_000F9FD0(t, n->right);
    if (&n->value) {
        if (&n->value.second) {
            if (&n->value.second) {
                if (&n->value.second) {
                    W16LIt ret;
                    W16LIt first;
                    W16LIt last;
                    func_000FA4A0(&last, &n->value.second);
                    func_000FA490(&first, &n->value.second);
                    if (func_000FA470(&first, &last)) {
                        func_000FA460(&ret, &last);
                    } else {
                        W16LNode* f = func_000FA450(&first);
                        func_000FA430(f, *(W16LNode**)func_000FA450(&last));
                        while (func_000FA320(&first, &last)) {
                            void* va = func_000FA420(&n->value.second);
                            func_000FA390(va, func_000FA410(&first));
                            W16LNode* x = func_000FA450(&first);
                            func_000FA370(&first);
                            func_000FA350(func_000FA360(&n->value.second), x, 1);
                            --*func_000FA340(&n->value.second);
                        }
                        func_000FA460(&ret, &last);
                    }
                }
            }
        }
    }
    operator delete(n);
}
