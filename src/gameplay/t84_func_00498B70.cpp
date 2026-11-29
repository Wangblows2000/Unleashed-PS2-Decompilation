#include "common.h"
extern "C" void func_000D6BF0(void* p);
struct VT { void (*manager)(void* a, void* b, s32 op); };
struct Fn {
    VT* vt;
    u8 functor[8];
    void clear() {
        if (vt) {
            if (vt->manager) vt->manager(functor, functor, 1);
            vt = 0;
        }
    }
    ~Fn() { clear(); }
};
struct E {
    s32 a;
    Fn f;
    static void operator delete(void* p) { func_000D6BF0(p); }
};
struct Node { Node* prev; Node* next; E* val; };
struct It {
    Node* p;
    It(Node* q) : p(q) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return p != o.p; }
    It& operator++() { p = p->next; return *this; }
    E*& operator*() const { return p->val; }
};
struct List {
    s32 size;
    Node* sprev;
    Node* snext;
};
struct Ret { int v; Ret() {} };
extern "C" List D_00898230;
extern "C" u8 D_00873878;
extern "C" void func_00109B10(Ret*, List*, Node**, Node**);
extern "C" void func_00498B70() {
    if (D_00873878) {
        if (D_00898230.size) {
            It i(D_00898230.snext);
            It e((Node*)&D_00898230.sprev);
            for (; i != e; ++i) {
                E* x = *i;
                if (x) {
                    delete x;
                    *i = 0;
                }
            }
        }
        Ret ret;
        Node* v;
        Node* p;
        p = (Node*)&D_00898230.sprev;
        v = D_00898230.snext;
        func_00109B10(&ret, &D_00898230, &v, &p);
    }
    D_00873878 = 0;
}
