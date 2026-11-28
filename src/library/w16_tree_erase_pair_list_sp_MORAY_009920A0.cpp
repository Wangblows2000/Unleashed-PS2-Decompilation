// Template (19 addresses: more than match_family's 10 placeholders, so instances are generated and verified
// one by one with match_function.py; @Bn@ are extra address placeholders filled by the w16 generator).
// MSL red-black tree subtree destroy for a map<u32, list<boost::shared_ptr<T> > >: value_type pair CD_00992580
// (out-of-line destructor) = {u32 key; list at +4 {size 0, header {prev, next} at +4}}. Same two-level
// recursion pattern as w8_msl_tree_strfunc_erase (level 1: getters 009926B0/00992670 and ~pair called; level 2:
// destroy 00992680 and deallocate 00992660 called), written out explicitly (reconstruction device). At level 0 the
// inlined ~pair -> ~list -> erase(begin(), end()) calls every list/iterator helper out of line (the original
// inliner's depth limit): end 00992570, begin 00992560, iterator == 00992540, iterator copy 00992530, node() 00992520,
// unlink(first, last_prev) 00992500, value allocator 009924F0, &*it 009924E0, value destroy 00992460, ++it 00992440, node
// allocator 00992430, deallocate 00992420, size reference 00992410, iterator != 009923F0. Iterators are returned through
// a hidden pointer and passed by address (user copy constructor). Helper roles TENTATIVE (read from bodies).
// SYMBOL: func_009920A0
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
struct CD_00992580 {
    u32 first;
    W16List second;
    ~CD_00992580();
};
struct W16Node_009920A0 {
    W16Node_009920A0* left;
    W16Node_009920A0* right;
    W16Node_009920A0* parent;
    CD_00992580 value;
};
struct W16Tree_009920A0;
extern "C" void* func_009926B0(W16Tree_009920A0* t);
extern "C" void* func_00992670(W16Tree_009920A0* t);
extern "C" void func_00992680(void* alloc, CD_00992580* p);
extern "C" void func_00992660(void* alloc, W16Node_009920A0* p, u32 n);
extern "C" void func_009920A0(W16Tree_009920A0* t, W16Node_009920A0* n);
extern "C" void func_00992570(W16LIt* r, W16List* l);
extern "C" void func_00992560(W16LIt* r, W16List* l);
extern "C" int func_00992540(W16LIt* a, W16LIt* b);
extern "C" W16LIt* func_00992530(W16LIt* r, W16LIt* a);
extern "C" W16LNode* func_00992520(W16LIt* a);
extern "C" void func_00992500(W16LNode* f, W16LNode* l);
extern "C" void* func_009924F0(W16List* l);
extern "C" void* func_009924E0(W16LIt* a);
extern "C" void func_00992460(void* alloc, void* p);
extern "C" W16LIt* func_00992440(W16LIt* a);
extern "C" void* func_00992430(W16List* l);
extern "C" void func_00992420(void* alloc, W16LNode* p, u32 n);
extern "C" u32* func_00992410(W16List* l);
extern "C" int func_009923F0(W16LIt* a, W16LIt* b);
inline void w16_erase2_009920A0(W16Tree_009920A0* t, W16Node_009920A0* n) {
    if (n->left) func_009920A0(t, n->left);
    if (n->right) func_009920A0(t, n->right);
    func_00992680(func_009926B0(t), &n->value);
    func_00992660(func_00992670(t), n, 1);
}
inline void w16_erase1_009920A0(W16Tree_009920A0* t, W16Node_009920A0* n) {
    if (n->left) w16_erase2_009920A0(t, n->left);
    if (n->right) w16_erase2_009920A0(t, n->right);
    func_009926B0(t);
    n->value.~CD_00992580();
    func_00992670(t);
    operator delete(n);
}
extern "C" void func_009920A0(W16Tree_009920A0* t, W16Node_009920A0* n) {
    if (n->left) w16_erase1_009920A0(t, n->left);
    if (n->right) w16_erase1_009920A0(t, n->right);
    if (&n->value) {
        if (&n->value.second) {
            if (&n->value.second) {
                if (&n->value.second) {
                    W16LIt ret;
                    W16LIt first;
                    W16LIt last;
                    func_00992570(&last, &n->value.second);
                    func_00992560(&first, &n->value.second);
                    if (func_00992540(&first, &last)) {
                        func_00992530(&ret, &last);
                    } else {
                        W16LNode* f = func_00992520(&first);
                        func_00992500(f, *(W16LNode**)func_00992520(&last));
                        while (func_009923F0(&first, &last)) {
                            void* va = func_009924F0(&n->value.second);
                            func_00992460(va, func_009924E0(&first));
                            W16LNode* x = func_00992520(&first);
                            func_00992440(&first);
                            func_00992420(func_00992430(&n->value.second), x, 1);
                            --*func_00992410(&n->value.second);
                        }
                        func_00992530(&ret, &last);
                    }
                }
            }
        }
    }
    operator delete(n);
}
