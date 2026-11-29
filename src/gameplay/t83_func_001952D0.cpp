#include "common.h"
extern "C" void func_000D6BF0(void*);
struct FnVt { void (*manage)(void*, void*, int); };
struct Fn {
    FnVt* vt;
    char st[8];
};
inline void fn_clear(Fn* f) {
    if (f->vt) {
        if (f->vt->manage) f->vt->manage(f->st, f->st, 1);
        f->vt = 0;
    }
}
inline void fn_del(Fn* f) { if (f) fn_clear(f); }
struct T { s32 a; Fn f; };
inline void t_del(T* p) { if (p) { fn_del(&p->f); func_000D6BF0(p); } }
struct Node { Node* prev; Node* next; T* val; };
struct It {
    Node* n;
    It(Node* p) : n(p) {}
    It(const It& o) : n(o.n) {}
    bool operator==(const It& o) const { return n == o.n; }
    bool operator!=(const It& o) const { return n != o.n; }
    void operator++() { n = n->next; }
    T*& operator*() const { return n->val; }
};
struct List {
    s32 size;
    Node sent;
    It begin() { return It(sent.next); }
    It end() { return It(&sent); }
};
extern "C" List D_00880150;
extern "C" u8 D_00872E54;
extern "C" It func_00109B10(List*, It, It);
extern "C" void func_001952D0(void) {
    if (D_00872E54) {
        if (D_00880150.size != 0) {
            It it = D_00880150.begin();
            It e = D_00880150.end();
            for (; it != e; ++it) {
                T* p = *it;
                if (p) { t_del(p); *it = 0; }
            }
        }
        func_00109B10(&D_00880150, D_00880150.begin(), D_00880150.end());
    }
    D_00872E54 = 0;
}
