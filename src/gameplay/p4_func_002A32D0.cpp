#include "common.h"
struct Node { Node* prev; Node* next; };
struct It {
    Node* p;
    It(Node* x) : p(x) {}
    It& operator++() { p = p->next; return *this; }
    It& operator--() { p = p->prev; return *this; }
};
struct List { u32 size; Node head; It begin() { return It(head.next); } It end() { return It(&head); } };
inline void advance(It& it, s32 n) {
    if (n >= 0) {
        while (n > 0) { ++it; --n; }
    } else {
        while (n < 0) { --it; ++n; }
    }
}
extern "C" void func_002A32D0(It* out, List* l, s32 n) {
    It it(0);
    if ((u32)n <= (l->size >> 1)) {
        it = l->begin();
        advance(it, n);
    } else {
        it = l->end();
        advance(it, n - l->size);
    }
    *out = it;
}
