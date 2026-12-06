#include "common.h"
extern "C" u8 D_00851F00[];
extern "C" u8 D_00851F10[];
extern "C" u8 D_00851F60[];
extern "C" u8 D_0084A130[];
extern "C" u8 D_00850370[];
struct O { void func_002838E0(int); };
typedef void (O::*PM)(int);
struct Node { Node* prev; Node* next; O* val; };
struct It {
    Node* p;
    It(Node* q) : p(q) {}
    It(const It& o) : p(o.p) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return !(*this == o); }
    bool operator!=(Node* q) const { return p != q; }
    It& operator++() { p = p->next; return *this; }
    O* operator*() const { return p->val; }
};
class UnkVirt_00282300 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual int v6(); };
class UnkDtor_00282300 { public: virtual void d0(int); };
class UnkAlloc_00282300 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void Free(void*); };
extern "C" It func_00109B10(void*, It, It);
extern "C" void func_0028DF20(void*);
extern "C" void func_002835E0(void*, void*);
extern "C" void func_00283180(void*, void*);
extern "C" void func_002830A0(void*, int);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void*, int);
extern "C" UnkAlloc_00282300* func_0028DEE0();
struct T54 { int x0; void* root; ~T54() { if (root) func_002835E0(this, root); } };
struct T20 { int x0; void* root; ~T20() { if (root) func_00283180(this, root); } };
static inline void dtT54(T54* t) { if (t) t->~T54(); }
static inline void dtT20(T20* t) { if (t) t->~T20(); }
static inline void dtV(void* p, u8* vt) { if (p) { *(void**)p = vt; CSDLIB_RCPtrAbs_Construct2(p, 0); } }
struct S28 {
    void* vt0; void* vt4; int x8; int xC; void* vt10; int x14; Node* sprev; Node* snext; T20 m20; int pad28[2]; int x30;
    UnkDtor_00282300* x34; UnkDtor_00282300* x38; int x3C; int x40; int m44[2]; int m4C[2]; T54 m54; int pad5C[2]; void* x64;
};
extern "C" S28* CSDLIB_CResourceBase_CSDLIB_Node_Construct(S28* self, short flag) {
    if (self) {
        self->vt0 = D_00851F00;
        self->vt10 = D_00851F10;
        int v = ((UnkVirt_00282300*)self)->v6();
        PM pm = &O::func_002838E0;
        Node* e = (Node*)&self->sprev;
        for (It it = self->snext; it != e; ++it) ((*it)->*pm)(v);
        func_00109B10(&self->x14, It(self->snext), It((Node*)&self->sprev));
        if (self->x34) { self->x34->d0(-1); self->x34 = 0; }
        if (self->x38) { self->x38->d0(-1); self->x38 = 0; }
        func_0028DF20(self->x64);
        dtT54(&self->m54);
        dtV(self->m4C, D_00850370);
        dtV(self->m44, D_00850370);
        dtT20(&self->m20);
        func_002830A0(&self->vt10, 0);
        if (self) {
            self->vt0 = D_00851F60;
            self->xC = 0;
            dtV(&self->vt4, D_0084A130);
        }
        if (flag > 0) func_0028DEE0()->Free(self);
    }
    return self;
}
/* CSDLIB_CResourceBase_CSDLIB_Node_Construct was func_00282300 (address 0x00282300); evidence: analysis/naming/names.csv */
