// Family template: MSL red-black tree subtree copy (copy(t, src): allocate a node, copy both subtrees
// recursively, construct the value, copy the colour) for a map<string, P*> (value_type pair: MSL string + cloning pointer, copied as
// p ? p->clone() (vtable slot 2) : 0;
// the inline string copy constructor calls func_000DD1C0 / the w16 replace func_000DCE20). Node {left 0,
// right 4, parent|colour bit 0 at 8, value 0xC}, 0x1C bytes. Same two-level inline pattern as the w16 tree
// erase families, written out explicitly (reconstruction device): level 0 inlines operator new + allocation
// failure report (func_0067D008(D_0077F760[0]->unkC, D_@A7@); func_0067B560()), the pair copy constructor
// (placement new), set_parent and the colour copy; level 1 calls node-allocator getter @A0@, allocate @A1@,
// set_parent @A2@, value-allocator getter @A3@, construct @A4@, colour getter @A5@ and set_colour @A6@;
// level 2 recurses. The level-0 colour copy goes through int-valued inline colour helpers (materialised flag). Roles TENTATIVE (layout read from the code).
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
struct W16CloneT {
    virtual void v0();
    virtual void v1();
    virtual W16CloneT* clone() const;
};
struct W16PairStrCloneT {
    W16TStr first;
    W16CloneT* second;
    W16PairStrCloneT(const W16PairStrCloneT& v) {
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
extern "C" char D_@A7@[];
struct W16CNode_@SELF@ {
    W16CNode_@SELF@* left;
    W16CNode_@SELF@* right;
    u32 pc;
    W16PairStrCloneT value;
};
struct W16CTree_@SELF@;
extern "C" void* func_@A0@(W16CTree_@SELF@* t);
extern "C" W16CNode_@SELF@* func_@A1@(void* a, u32 n, const void* hint);
extern "C" u32* func_@A2@(u32* pc, W16CNode_@SELF@* p);
extern "C" void* func_@A3@(W16CTree_@SELF@* t);
extern "C" void func_@A4@(void* a, W16PairStrCloneT* p, const W16PairStrCloneT* v);
extern "C" bool func_@A5@(const W16CNode_@SELF@* n);
extern "C" void func_@A6@(W16CNode_@SELF@* n, bool c);
extern "C" W16CNode_@SELF@* func_@SELF@(W16CTree_@SELF@* t, const W16CNode_@SELF@* src);
inline int w16_color_@SELF@(const W16CNode_@SELF@* n) { return (n->pc & 1) != 0; }
inline void w16_set_color_@SELF@(W16CNode_@SELF@* n, int c) {
    if (c) n->pc |= 1;
    else n->pc &= ~1;
}
inline W16CNode_@SELF@* w16_copy1_@SELF@(W16CTree_@SELF@* t, const W16CNode_@SELF@* s) {
    W16CNode_@SELF@* x = func_@A1@(func_@A0@(t), 1, 0);
    x->right = 0;
    x->left = 0;
    if (s->left) {
        x->left = func_@SELF@(t, s->left);
        func_@A2@(&x->left->pc, x);
    }
    if (s->right) {
        x->right = func_@SELF@(t, s->right);
        func_@A2@(&x->right->pc, x);
    }
    func_@A4@(func_@A3@(t), &x->value, &s->value);
    func_@A6@(x, func_@A5@(s));
    return x;
}
extern "C" W16CNode_@SELF@* func_@SELF@(W16CTree_@SELF@* t, const W16CNode_@SELF@* src) {
    W16CNode_@SELF@* n = (W16CNode_@SELF@*)operator new(0x1C);
    if (!n) {
        func_0067D008(D_0077F760[0]->unkC, D_@A7@);
        func_0067B560();
    }
    n->right = 0;
    n->left = 0;
    if (src->left) {
        W16CNode_@SELF@* x = w16_copy1_@SELF@(t, src->left);
        n->left = x;
        x->pc = (u32)n | (x->pc & 1);
    }
    if (src->right) {
        W16CNode_@SELF@* x = w16_copy1_@SELF@(t, src->right);
        n->right = x;
        x->pc = (u32)n | (x->pc & 1);
    }
    new (&n->value) W16PairStrCloneT(src->value);
    w16_set_color_@SELF@(n, w16_color_@SELF@(src));
    return n;
}
