#include "common.h"

struct Node { Node* prev; Node* next; s32 v; };
struct It {
    Node* p;
    It() {}
    It(Node* n) : p(n) {}
    It(const It& o) : p(o.p) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return p != o.p; }
    It& operator++() { p = p->next; return *this; }
    s32& operator*() const { return p->v; }
};
struct List;
extern "C" It func_00109B10(List* l, It first, It last);
struct Pred {
    s32 unk;
    s32* val;
    bool operator()(s32 x) const { return x == *val; }
};
struct List {
    s32 count;
    Node* tail;
    Node* head;
    It begin() { return It(head); }
    It end() { return It((Node*)&tail); }
};

extern "C" void func_0010A300(List* l, Pred pred)
{
    It first = l->begin();
    It last = l->end();
    while (first != last) {
        if (pred(*first)) {
            It next = first;
            ++next;
            while (next != last) {
                if (!pred(*next)) break;
                ++next;
            }
            first = func_00109B10(l, first, next);
            if (first == last) return;
        }
        ++first;
    }
}
