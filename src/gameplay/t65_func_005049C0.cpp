#include "common.h"
extern "C" void func_000D6BF0(void* p);
struct Node { Node* prev; Node* next; };
struct It {
    Node* p;
    It(Node* q) : p(q) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return p != o.p; }
};
struct CD_005049C0 {
    u32 n;
    Node s;
    ~CD_005049C0();
    void operator delete(void* p) { func_000D6BF0(p); }
};
CD_005049C0::~CD_005049C0() {
    It l(&s);
    It f(s.next);
    if (f.p != l.p) {
        Node* a = l.p->prev;
        f.p->prev->next = a->next;
        a->next->prev = f.p->prev;
        while (f != l) {
            It t = f;
            f.p = f.p->next;
            func_000D6BF0(t.p);
            --n;
        }
    }
}
