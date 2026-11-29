#include "common.h"
extern "C" void func_000D6BF0(void*);
struct Str { u32 flag; u32 pad; char* p; ~Str() { if (flag & 1) func_000D6BF0(p); } };
struct Node { Node* prev; Node* next; Str v; };
struct It { Node* p; It(Node* n) : p(n) {} It(const It& o) : p(o.p) {} };
struct L { s32 size; };
static inline void destroy(Str* s) { if (s) s->~Str(); }
extern "C" It func_002A2FC0(L* l, It first, It last) {
    if (first.p == last.p) return last;
    Node* lp = last.p->prev;
    first.p->prev->next = lp->next;
    lp->next->prev = first.p->prev;
    while (first.p != last.p) {
        destroy(&first.p->v);
        Node* n = first.p;
        first.p = n->next;
        func_000D6BF0(n);
        l->size--;
    }
    return last;
}
