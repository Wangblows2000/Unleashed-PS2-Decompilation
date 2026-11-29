#include "common.h"
struct Node { Node* prev; Node* next; u32 val; };
struct It {
    Node* p;
    It(Node* q) : p(q) {}
    It(const It& o) : p(o.p) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return p != o.p; }
    It& operator++() { p = p->next; return *this; }
    Node* operator->() const { return p; }
};
struct List {
    int count;
    Node head;
    It begin() { return It(head.next); }
    It end() { return It(&head); }
};
extern "C" void func_001FE630(List* l, It pos, List* x);
static inline void transfer(Node* pos, Node* first, Node* last) {
    Node* lp = last->prev;
    first->prev->next = lp->next;
    lp->next->prev = first->prev;
    pos->prev->next = first;
    first->prev = pos->prev;
    pos->prev = lp;
    lp->next = pos;
}
extern "C" void func_001FE4D0(List* l, List* x) {
    if (l != x) {
        It first1 = l->begin();
        It last1 = l->end();
        It first2 = x->begin();
        It last2 = x->end();
        while (first1 != last1 && first2 != last2) {
            if (first2->val < first1->val) {
                int n = 1;
                It next = first2;
                ++next;
                while (next != last2) {
                    if (!(next->val < first1->val)) break;
                    ++next;
                    ++n;
                }
                transfer(first1.p, first2.p, next.p);
                x->count -= n;
                l->count += n;
                first2 = next;
            }
            ++first1;
        }
        if (first2 != last2) func_001FE630(l, first1, x);
    }
}
