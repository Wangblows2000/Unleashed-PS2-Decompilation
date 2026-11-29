#include "common.h"
extern "C" void func_000D6BF0(void* p);
class T { public: virtual ~T(); };
struct Node { Node* prev; Node* next; T val; };
struct It {
    Node* p;
    It(Node* q) : p(q) {}
    It(const It& o) : p(o.p) {}
    bool operator!=(const It& o) const { return p != o.p; }
};
struct L { u32 n; };
extern "C" It func_0050A020(L* self, It f, It l) {
    Node* fp = f.p;
    Node* lp = l.p;
    if (fp == lp) return It(lp);
    Node* a = lp->prev;
    fp->prev->next = a->next;
    a->next->prev = fp->prev;
    while (f != l) {
        f.p->val.~T();
        Node* t = f.p;
        f.p = t->next;
        func_000D6BF0(t);
        --self->n;
    }
    return It(l.p);
}
