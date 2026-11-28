// Family template: find-or-insert (map<string, boost::function>::operator[] core) of a red-black tree whose
// ordering is the three-way compare func_@A0@(a, b) < 0 on string keys at node + 0xC. Walk from the header at
// tree + 4 recording parent, last-left flag, all-left flag and the last node not greater than the key; found ->
// &node->value; otherwise a temporary value_type(key, function()) is built inline (MSL string copy through
// func_000DD1C0 / func_000DCE20, function copy through manager(&src, &dst, 0)), inserted through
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
struct W16Raw12 {
    u32 w[3];
};
extern "C" W16TStr* func_000DCE20(W16TStr* self, u32 pos, u32 n1, const char* first, const char* last, W16FwdTag tag);
extern "C" void func_000DD1C0(W16TStr* self, u32 n);
extern "C" void func_000D6BF0(void* p);
struct W16FoiStr {
    W16TStr s;
    W16FoiStr(const W16FoiStr& o) {
        if (!(o.s.w0 & 1)) {
            *(W16Raw12*)this = *(const W16Raw12*)&o;
        } else {
            u32* w = (u32*)this;
            for (u32 i = 0; i < 3; i++) w[i] = 0;
            func_000DD1C0(&s, o.s.size_);
            func_000DCE20(&s, 0, 0, o.s.data, o.s.data + o.s.size_, W16FwdTag());
        }
    }
    ~W16FoiStr() {
        if (s.w0 & 1) func_000D6BF0(s.data);
    }
};
struct W16FoiFnVt {
    void (*manager)(const void* in, void* out, s32 op);
};
struct W16FoiFn {
    W16FoiFnVt* vtable;
    u32 functor[4];
    bool empty() const { return !vtable; }
    W16FoiFn() : vtable(0) {}
    W16FoiFn(const W16FoiFn& o) {
        vtable = 0;
        if (!o.empty()) {
            vtable = o.vtable;
            o.vtable->manager(&o.functor, &functor, 0);
        }
    }
    ~W16FoiFn() {
        if (vtable) {
            if (vtable->manager) vtable->manager(&functor, &functor, 1);
            vtable = 0;
        }
    }
};
struct W16FoiPair {
    W16FoiStr first;
    W16FoiFn second;
    W16FoiPair(const W16FoiStr& k, const W16FoiFn& v) : first(k), second(v) {}
};
struct W16FoiNode_@SELF@ {
    W16FoiNode_@SELF@* left;
    W16FoiNode_@SELF@* right;
    u32 pc;
    W16FoiPair value;
};
struct W16FoiTree_@SELF@ {
    u32 size;
    W16FoiNode_@SELF@* root;
};
extern "C" s32 func_@A0@(const W16FoiStr* a, const W16FoiStr* b);
inline s32 w16_foi_less_@A0@(const W16FoiStr& a, const W16FoiStr& b) { return func_@A0@(&a, &b) < 0; }
extern "C" W16FoiNode_@SELF@* func_@A1@(W16FoiTree_@SELF@* t, W16FoiNode_@SELF@* parent, bool comp, bool leftmost, const W16FoiPair& v);
extern "C" W16FoiPair* func_@SELF@(W16FoiTree_@SELF@* t, const W16FoiStr& k) {
    W16FoiNode_@SELF@* y = 0;
    W16FoiNode_@SELF@* parent = (W16FoiNode_@SELF@*)&t->root;
    W16FoiNode_@SELF@* x = t->root;
    bool left = true;
    bool leftmost = true;
    while (x) {
        parent = x;
        if (w16_foi_less_@A0@(k, x->value.first)) {
            left = true;
            x = x->left;
        } else {
            y = x;
            left = false;
            x = x->right;
            leftmost = false;
        }
    }
    if (y == 0 || w16_foi_less_@A0@(y->value.first, k))
        return &func_@A1@(t, parent, left, leftmost, W16FoiPair(k, W16FoiFn()))->value;
    return &y->value;
}
