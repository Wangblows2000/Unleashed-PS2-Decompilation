#include "common.h"
extern "C" u32 D_00872F48;
extern "C" void* func_001ECFA0(u32 a);
extern "C" void func_001F25C0(void* a, void* b);
extern "C" void func_000D6BF0(void* p);
class UnkVirt_00225E10_A { public: virtual ~UnkVirt_00225E10_A(); };
class UnkVirt_00225E10_B { public: virtual ~UnkVirt_00225E10_B(); virtual void v1(); virtual void v2(void* a); };
template <class T> static inline void SafeDelete(T*& p) {
    if (p) {
        delete p;
        p = 0;
    }
}
struct V {
    char pad0[8];
    UnkVirt_00225E10_A* p8;
    UnkVirt_00225E10_B* pC;
    ~V() {
        if (pC) {
            pC->v2(func_001ECFA0(D_00872F48));
            SafeDelete(pC);
        }
        if (p8) {
            func_001F25C0(func_001ECFA0(D_00872F48), p8);
            SafeDelete(p8);
        }
    }
};
struct Node { Node* prev; Node* next; V val; };
struct It {
    Node* n;
    It(Node* p) : n(p) {}
    It(const It& o) : n(o.n) {}
};
struct UnkList_00225E10 {
    u32 size;
    It erase(It first, It last);
};
It UnkList_00225E10::erase(It first, It last) {
    Node* f = first.n;
    Node* l = last.n;
    if (f == l) return last;
    Node* lp = l->prev;
    f->prev->next = lp->next;
    lp->next->prev = f->prev;
    while (first.n != last.n) {
        (&first.n->val)->~V();
        Node* n = first.n;
        first.n = n->next;
        func_000D6BF0(n);
        --size;
    }
    return last;
}
