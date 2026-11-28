// Family template: red-black tree "insert node at" (as w12_msl_tree_insert_node_vx) for a map<string, P*> (cloning
// pointer: v.second ? v.second->clone() (vtable slot 2) : 0) whose node value is built inline: length check (size > 0xFFFFFFFE -> D_@A0@ report + abort), node =
// operator new(0x1C) (null -> D_@A1@ report + abort), placement new of the pair copy constructor (inline MSL
// string copy through func_000DD1C0 / the w16 replace func_000DCE20), links cleared, parent stored with the
// colour bit kept, child link chosen by comp, ++size, rebalance func_@A2@(node, root), header link updated when
// leftmost. Roles TENTATIVE.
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
#ifndef DEF_W16_STRCOPY_FIXED
#define DEF_W16_STRCOPY_FIXED
struct W16Raw12 {
    u32 w[3];
};
#endif
extern "C" W16TStr* func_000DCE20(W16TStr* self, u32 pos, u32 n1, const char* first, const char* last, W16FwdTag tag);
extern "C" void func_000DD1C0(W16TStr* self, u32 n);
inline void w16_str_copy_000DCE20(W16TStr* self, const W16TStr* o) {
    if (!(o->w0 & 1)) {
        *(W16Raw12*)self = *(const W16Raw12*)o;
    } else {
        u32* w = (u32*)self;
        for (u32 i = 0; i < 3; i++) w[i] = 0;
        func_000DD1C0(self, o->size_);
        func_000DCE20(self, 0, 0, o->data, o->data + o->size_, W16FwdTag());
    }
}
struct W16CloneI {
    virtual void v0();
    virtual void v1();
    virtual W16CloneI* clone() const;
};
struct W16PairStrCloneI {
    W16TStr first;
    W16CloneI* second;
    W16PairStrCloneI(const W16PairStrCloneI& v) {
        w16_str_copy_000DCE20(&first, &v.first);
        second = v.second ? v.second->clone() : 0;
    }
};
inline void* operator new(unsigned int, void* p) { return p; }
struct UnkStdio16C {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    void* unkC;
};
extern "C" UnkStdio16C* D_0077F760[];
extern "C" void func_0067D008(void* f, const char* s);
extern "C" void func_0067B560();
void* operator new(unsigned int n);
extern "C" char D_@A0@[];
extern "C" char D_@A1@[];
struct W16INode_@SELF@ {
    W16INode_@SELF@* left;
    W16INode_@SELF@* right;
    u32 pc;
    W16PairStrCloneI value;
};
struct W16ITree_@SELF@ {
    u32 size;
    W16INode_@SELF@* root;
    u32 unk8;
    W16INode_@SELF@* leftmost;
};
extern "C" void func_@A2@(W16INode_@SELF@* n, W16INode_@SELF@* root);
extern "C" W16INode_@SELF@* func_@SELF@(W16ITree_@SELF@* t, W16INode_@SELF@* parent, bool comp, bool leftmost, const W16PairStrCloneI& v) {
    if (t->size > 0xFFFFFFFEu) {
        func_0067D008(D_0077F760[0]->unkC, D_@A0@);
        func_0067B560();
    }
    W16INode_@SELF@* n = (W16INode_@SELF@*)operator new(0x1C);
    if (n == 0) {
        func_0067D008(D_0077F760[0]->unkC, D_@A1@);
        func_0067B560();
    }
    new (&n->value) W16PairStrCloneI(v);
    n->right = 0;
    n->left = 0;
    n->pc = (u32)parent | (n->pc & 1);
    if (comp) parent->left = n;
    else parent->right = n;
    t->size++;
    func_@A2@(n, t->root);
    if (leftmost) t->leftmost = n;
    return n;
}
