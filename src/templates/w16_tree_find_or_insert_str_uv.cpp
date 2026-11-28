// Family template: find-or-insert (map<string, V>::operator[] core; value_type(key, U()) where U is a 4-byte owner of a {u32, shared_ptr, shared_ptr} block (ctor func_@A4@ out of line, dtor inline), V(U) via func_@A5@, ~V func_@A6@(this, -1)) of a red-black tree whose
// ordering is the three-way compare func_@A0@(a, b) < 0 on string keys at node + 0xC. Walk from the header at
// tree + 4 recording parent, last-left flag, all-left flag and the last node not greater than the key; found ->
// &node->value; otherwise a temporary value_type(key, U()) is built (string copy ctor func_@A2@, string dtor func_@A3@(this, -1), both out of line), inserted through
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
extern "C" void func_@A3@(void* self, s32 flag);
extern "C" void func_000D6BF0(void* p);
struct W16FoiUVUVStr {
    W16TStr s;
    W16FoiUVUVStr(const W16FoiUVUVStr& o) { func_@A2@(this, &o); }
    ~W16FoiUVUVStr() { func_@A3@(this, -1); }
};
struct W16FoiUVUVSpBase {
    long use_count_;
    long weak_count_;
    virtual ~W16FoiUVUVSpBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct W16FoiUVUVCount {
    W16FoiUVUVSpBase* pi_;
    ~W16FoiUVUVCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct W16FoiUVUVSp {
    void* px;
    W16FoiUVUVCount pn;
};
struct W16FoiUVUVImpl {
    u32 unk0;
    W16FoiUVUVSp a;
    W16FoiUVUVSp b;
};
inline void operator delete(void* p) { func_000D6BF0(p); }
extern "C" void func_@A4@(void* self);
struct W16FoiUVU {
    W16FoiUVUVImpl* p;
    W16FoiUVU() { func_@A4@(this); }
    ~W16FoiUVU() { delete p; }
};
extern "C" void func_@A5@(void* self, const W16FoiUVU* o);
extern "C" void func_@A6@(void* self, s32 flag);
struct W16FoiUVV {
    u32 w[4];
    W16FoiUVV(const W16FoiUVU& o) { func_@A5@(this, &o); }
    ~W16FoiUVV() { func_@A6@(this, -1); }
};
struct W16FoiPairUV {
    W16FoiUVUVStr first;
    W16FoiUVV second;
    W16FoiPairUV(const W16FoiUVUVStr& k, const W16FoiUVU& v) : first(k), second(v) {}
};
struct W16FoiUVUVNode_@SELF@ {
    W16FoiUVUVNode_@SELF@* left;
    W16FoiUVUVNode_@SELF@* right;
    u32 pc;
    W16FoiPairUV value;
};
struct W16FoiUVUVTree_@SELF@ {
    u32 size;
    W16FoiUVUVNode_@SELF@* root;
};
extern "C" s32 func_@A0@(const W16FoiUVUVStr* a, const W16FoiUVUVStr* b);
inline s32 w16_foiuv_less_@A0@(const W16FoiUVUVStr& a, const W16FoiUVUVStr& b) { return func_@A0@(&a, &b) < 0; }
extern "C" W16FoiUVUVNode_@SELF@* func_@A1@(W16FoiUVUVTree_@SELF@* t, W16FoiUVUVNode_@SELF@* parent, bool comp, bool leftmost, const W16FoiPairUV& v);
extern "C" W16FoiPairUV* func_@SELF@(W16FoiUVUVTree_@SELF@* t, const W16FoiUVUVStr& k) {
    W16FoiUVUVNode_@SELF@* y = 0;
    W16FoiUVUVNode_@SELF@* parent = (W16FoiUVUVNode_@SELF@*)&t->root;
    W16FoiUVUVNode_@SELF@* x = t->root;
    bool left = true;
    bool leftmost = true;
    while (x) {
        parent = x;
        if (w16_foiuv_less_@A0@(k, x->value.first)) {
            left = true;
            x = x->left;
        } else {
            y = x;
            left = false;
            x = x->right;
            leftmost = false;
        }
    }
    if (y == 0 || w16_foiuv_less_@A0@(y->value.first, k))
        return &func_@A1@(t, parent, left, leftmost, W16FoiPairUV(k, W16FoiUVU()))->value;
    return &y->value;
}
