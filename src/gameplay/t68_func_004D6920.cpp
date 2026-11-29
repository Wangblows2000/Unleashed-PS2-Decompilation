#include "common.h"
extern "C" void func_000D6BF0(void* p);
struct Str { u32 flags; u32 len; void* ptr; ~Str() { if (flags & 1) func_000D6BF0(ptr); } };
struct Node { Node* prev; Node* next; Str val; };
struct It { Node* p; It(const It& o) : p(o.p) {} };
static inline void destroy(Str* s) { if (s) s->~Str(); }
extern "C" It func_004D6920(int* size, It first, It last) {
    if (first.p == last.p) return last;
    Node* l = last.p->prev;
    first.p->prev->next = l->next;
    l->next->prev = first.p->prev;
    while (first.p != last.p) {
        destroy(&first.p->val);
        Node* n = first.p;
        first.p = n->next;
        func_000D6BF0(n);
        --*size;
    }
    return last;
}
