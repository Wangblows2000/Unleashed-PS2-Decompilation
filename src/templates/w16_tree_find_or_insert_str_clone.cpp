// Family template: find-or-insert (map<string, P> (P: cloning owner pointer, copy = o.p ? o.p->clone() (vtable slot 2) : 0, destroy = virtual delete)::operator[] core) of a red-black tree whose
// ordering is the three-way compare func_@A0@(a, b) < 0 on string keys at node + 0xC. Walk from the header at
// tree + 4 recording parent, last-left flag, all-left flag and the last node not greater than the key; found ->
// &node->value; otherwise a temporary value_type(key, P()) is built (string copy constructor out of line: func_@A2@), inserted through
// func_@A1@(tree, parent, left, leftmost, tmp) and destroyed. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W16STR_TAGFWD
#define DEF_W16STR_TAGFWD
struct W16TStrShort {
    u8 is_long : 1;
    u8 size : 7;
};
struct W16TStr {
    union {
        W16TStrShort s;
        u32 w0;
    };
    u32 size_;
    char* data;
    u32 size() const { return (w0 & 1) ? size_ : s.size; }
};
struct W16FwdTag {
    W16FwdTag() {}
};
#endif
extern "C" void func_@A2@(void* self, const void* o);
extern "C" void func_000D6BF0(void* p);
struct W16FoiClStr {
    W16TStr s;
    W16FoiClStr(const W16FoiClStr& o) { func_@A2@(this, &o); }
    ~W16FoiClStr() {
        if (s.w0 & 1) func_000D6BF0(s.data);
    }
};
struct W16FoiCloneI {
    virtual ~W16FoiCloneI();
    virtual void v1();
    virtual W16FoiCloneI* clone() const;
};
struct W16FoiCl {
    W16FoiCloneI* p;
    W16FoiCl() : p(0) {}
    W16FoiCl(const W16FoiCl& o) { p = o.p ? o.p->clone() : 0; }
    ~W16FoiCl() { delete p; }
};
struct W16FoiPairCl {
    W16FoiClStr first;
    W16FoiCl second;
    W16FoiPairCl(const W16FoiClStr& k, const W16FoiCl& v) : first(k), second(v) {}
};
struct W16FoiClNode_@SELF@ {
    W16FoiClNode_@SELF@* left;
    W16FoiClNode_@SELF@* right;
    u32 pc;
    W16FoiPairCl value;
};
struct W16FoiClTree_@SELF@ {
    u32 size;
    W16FoiClNode_@SELF@* root;
};
extern "C" s32 func_@A0@(const W16FoiClStr* a, const W16FoiClStr* b);
inline s32 w16_foicl_less_@A0@(const W16FoiClStr& a, const W16FoiClStr& b) { return func_@A0@(&a, &b) < 0; }
extern "C" W16FoiClNode_@SELF@* func_@A1@(W16FoiClTree_@SELF@* t, W16FoiClNode_@SELF@* parent, bool comp, bool leftmost, const W16FoiPairCl& v);
extern "C" W16FoiPairCl* func_@SELF@(W16FoiClTree_@SELF@* t, const W16FoiClStr& k) {
    W16FoiClNode_@SELF@* y = 0;
    W16FoiClNode_@SELF@* parent = (W16FoiClNode_@SELF@*)&t->root;
    W16FoiClNode_@SELF@* x = t->root;
    bool left = true;
    bool leftmost = true;
    while (x) {
        parent = x;
        if (w16_foicl_less_@A0@(k, x->value.first)) {
            left = true;
            x = x->left;
        } else {
            y = x;
            left = false;
            x = x->right;
            leftmost = false;
        }
    }
    if (y == 0 || w16_foicl_less_@A0@(y->value.first, k))
        return &func_@A1@(t, parent, left, leftmost, W16FoiPairCl(k, W16FoiCl()))->value;
    return &y->value;
}
