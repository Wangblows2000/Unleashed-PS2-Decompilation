// Family template: find(const string& k) of a red-black tree map keyed by an MSL string at node + 0xC with an
// inline std::less<string>: less(a, b) = func_@A0@(&a, 0, func_@A1@(&a) /* a.size() out of line */, b.data(),
// b.size()) < 0. Walk as w12_msl_tree_find_cmpfn (lower bound, then end if k < y->key). Iterator returned
// through the hidden pointer. MSL layout TENTATIVE.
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
extern "C" s32 func_@A0@(const W16TStr* self, u32 pos, u32 n1, const char* s, u32 n2);
extern "C" u32 func_@A1@(const W16TStr* self);
inline bool w16_fsl_less_@A0@(const W16TStr& a, const W16TStr& b) {
    const char* d;
    u32 n;
    if (!(b.w0 & 1)) {
        d = (const char*)&b + 1;
        n = b.s.size;
    } else {
        d = b.data;
        n = b.size_;
    }
    return func_@A0@(&a, 0, func_@A1@(&a), d, n) < 0;
}
struct W16FslNode {
    W16FslNode* left;
    W16FslNode* right;
    W16FslNode* parent;
    W16TStr key;
};
struct W16FslTree {
    u32 unk0;
    W16FslNode header;
};
struct W16FslIter {
    W16FslNode* node;
    W16FslIter(W16FslNode* n) : node(n) {}
};
extern "C" W16FslIter func_@SELF@(W16FslTree* t, const W16TStr& k) {
    W16FslNode* x = t->header.left;
    W16FslNode* y = &t->header;
    while (x != 0) {
        if (!w16_fsl_less_@A0@(x->key, k)) {
            y = x;
            x = x->left;
        } else {
            x = x->right;
        }
    }
    if (y == &t->header || w16_fsl_less_@A0@(k, y->key)) return W16FslIter(&t->header);
    return W16FslIter(y);
}
