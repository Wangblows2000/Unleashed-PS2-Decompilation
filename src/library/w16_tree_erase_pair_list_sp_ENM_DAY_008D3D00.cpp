// Template (19 addresses: more than match_family's 10 placeholders, so instances are generated and verified
// one by one with match_function.py; @Bn@ are extra address placeholders filled by the w16 generator).
// MSL red-black tree subtree destroy for a map<u32, list<boost::shared_ptr<T> > >: value_type pair CD_008D41E0
// (out-of-line destructor) = {u32 key; list at +4 {size 0, header {prev, next} at +4}}. Same two-level
// recursion pattern as w8_msl_tree_strfunc_erase (level 1: getters 008D4310/008D42D0 and ~pair called; level 2:
// destroy 008D42E0 and deallocate 008D42C0 called), written out explicitly (reconstruction device). At level 0 the
// inlined ~pair -> ~list -> erase(begin(), end()) calls every list/iterator helper out of line (the original
// inliner's depth limit): end 008D41D0, begin 008D41C0, iterator == 008D41A0, iterator copy 008D4190, node() 008D4180,
// unlink(first, last_prev) 008D4160, value allocator 008D4150, &*it 008D4140, value destroy 008D40C0, ++it 008D40A0, node
// allocator 008D4090, deallocate 008D4080, size reference 008D4070, iterator != 008D4050. Iterators are returned through
// a hidden pointer and passed by address (user copy constructor). Helper roles TENTATIVE (read from bodies).
// SYMBOL: func_008D3D00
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
struct CD_008D41E0 {
    u32 first;
    W16List second;
    ~CD_008D41E0();
};
struct W16Node_008D3D00 {
    W16Node_008D3D00* left;
    W16Node_008D3D00* right;
    W16Node_008D3D00* parent;
    CD_008D41E0 value;
};
struct W16Tree_008D3D00;
extern "C" void* func_008D4310(W16Tree_008D3D00* t);
extern "C" void* func_008D42D0(W16Tree_008D3D00* t);
extern "C" void func_008D42E0(void* alloc, CD_008D41E0* p);
extern "C" void func_008D42C0(void* alloc, W16Node_008D3D00* p, u32 n);
extern "C" void func_008D3D00(W16Tree_008D3D00* t, W16Node_008D3D00* n);
extern "C" void func_008D41D0(W16LIt* r, W16List* l);
extern "C" void func_008D41C0(W16LIt* r, W16List* l);
extern "C" int func_008D41A0(W16LIt* a, W16LIt* b);
extern "C" W16LIt* func_008D4190(W16LIt* r, W16LIt* a);
extern "C" W16LNode* func_008D4180(W16LIt* a);
extern "C" void func_008D4160(W16LNode* f, W16LNode* l);
extern "C" void* func_008D4150(W16List* l);
extern "C" void* func_008D4140(W16LIt* a);
extern "C" void func_008D40C0(void* alloc, void* p);
extern "C" W16LIt* func_008D40A0(W16LIt* a);
extern "C" void* func_008D4090(W16List* l);
extern "C" void func_008D4080(void* alloc, W16LNode* p, u32 n);
extern "C" u32* func_008D4070(W16List* l);
extern "C" int func_008D4050(W16LIt* a, W16LIt* b);
inline void w16_erase2_008D3D00(W16Tree_008D3D00* t, W16Node_008D3D00* n) {
    if (n->left) func_008D3D00(t, n->left);
    if (n->right) func_008D3D00(t, n->right);
    func_008D42E0(func_008D4310(t), &n->value);
    func_008D42C0(func_008D42D0(t), n, 1);
}
inline void w16_erase1_008D3D00(W16Tree_008D3D00* t, W16Node_008D3D00* n) {
    if (n->left) w16_erase2_008D3D00(t, n->left);
    if (n->right) w16_erase2_008D3D00(t, n->right);
    func_008D4310(t);
    n->value.~CD_008D41E0();
    func_008D42D0(t);
    operator delete(n);
}
extern "C" void func_008D3D00(W16Tree_008D3D00* t, W16Node_008D3D00* n) {
    if (n->left) w16_erase1_008D3D00(t, n->left);
    if (n->right) w16_erase1_008D3D00(t, n->right);
    if (&n->value) {
        if (&n->value.second) {
            if (&n->value.second) {
                if (&n->value.second) {
                    W16LIt ret;
                    W16LIt first;
                    W16LIt last;
                    func_008D41D0(&last, &n->value.second);
                    func_008D41C0(&first, &n->value.second);
                    if (func_008D41A0(&first, &last)) {
                        func_008D4190(&ret, &last);
                    } else {
                        W16LNode* f = func_008D4180(&first);
                        func_008D4160(f, *(W16LNode**)func_008D4180(&last));
                        while (func_008D4050(&first, &last)) {
                            void* va = func_008D4150(&n->value.second);
                            func_008D40C0(va, func_008D4140(&first));
                            W16LNode* x = func_008D4180(&first);
                            func_008D40A0(&first);
                            func_008D4080(func_008D4090(&n->value.second), x, 1);
                            --*func_008D4070(&n->value.second);
                        }
                        func_008D4190(&ret, &last);
                    }
                }
            }
        }
    }
    operator delete(n);
}
