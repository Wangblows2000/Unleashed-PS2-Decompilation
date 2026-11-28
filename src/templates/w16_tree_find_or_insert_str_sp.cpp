// Family template: find-or-insert (map<string, boost::shared_ptr<T> >::operator[] core) of a red-black tree whose
// ordering is the three-way compare func_@A0@(a, b) < 0 on string keys at node + 0xC. Walk from the header at
// tree + 4 recording parent, last-left flag, all-left flag and the last node not greater than the key; found ->
// &node->value; otherwise a temporary value_type(key, shared_ptr()) is built inline (MSL string copy through
// func_000DD1C0 / func_000DCE20, shared_ptr copy with add_ref), inserted through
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
struct W16FoiSpStr {
    W16TStr s;
    W16FoiSpStr(const W16FoiSpStr& o) {
        if (!(o.s.w0 & 1)) {
            *(W16Raw12*)this = *(const W16Raw12*)&o;
        } else {
            u32* w = (u32*)this;
            for (u32 i = 0; i < 3; i++) w[i] = 0;
            func_000DD1C0(&s, o.s.size_);
            func_000DCE20(&s, 0, 0, o.s.data, o.s.data + o.s.size_, W16FwdTag());
        }
    }
    ~W16FoiSpStr() {
        if (s.w0 & 1) func_000D6BF0(s.data);
    }
};
struct W16FoiSpBase {
    long use_count_;
    long weak_count_;
    virtual ~W16FoiSpBase();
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
struct W16FoiSp {
    void* px;
    W16FoiSpBase* pn;
    W16FoiSp() : px(0), pn(0) {}
    W16FoiSp(const W16FoiSp& o) : px(o.px), pn(o.pn) {
        if (pn != 0) ++pn->use_count_;
    }
    ~W16FoiSp() {
        if (pn != 0) pn->release();
    }
};
struct W16FoiPairSp {
    W16FoiSpStr first;
    W16FoiSp second;
    W16FoiPairSp(const W16FoiSpStr& k, const W16FoiSp& v) : first(k), second(v) {}
};
struct W16FoiSpNode_@SELF@ {
    W16FoiSpNode_@SELF@* left;
    W16FoiSpNode_@SELF@* right;
    u32 pc;
    W16FoiPairSp value;
};
struct W16FoiSpTree_@SELF@ {
    u32 size;
    W16FoiSpNode_@SELF@* root;
};
extern "C" s32 func_@A0@(const W16FoiSpStr* a, const W16FoiSpStr* b);
inline s32 w16_foisp_less_@A0@(const W16FoiSpStr& a, const W16FoiSpStr& b) { return func_@A0@(&a, &b) < 0; }
extern "C" W16FoiSpNode_@SELF@* func_@A1@(W16FoiSpTree_@SELF@* t, W16FoiSpNode_@SELF@* parent, bool comp, bool leftmost, const W16FoiPairSp& v);
extern "C" W16FoiPairSp* func_@SELF@(W16FoiSpTree_@SELF@* t, const W16FoiSpStr& k) {
    W16FoiSpNode_@SELF@* y = 0;
    W16FoiSpNode_@SELF@* parent = (W16FoiSpNode_@SELF@*)&t->root;
    W16FoiSpNode_@SELF@* x = t->root;
    bool left = true;
    bool leftmost = true;
    while (x) {
        parent = x;
        if (w16_foisp_less_@A0@(k, x->value.first)) {
            left = true;
            x = x->left;
        } else {
            y = x;
            left = false;
            x = x->right;
            leftmost = false;
        }
    }
    if (y == 0 || w16_foisp_less_@A0@(y->value.first, k))
        return &func_@A1@(t, parent, left, leftmost, W16FoiPairSp(k, W16FoiSp()))->value;
    return &y->value;
}
