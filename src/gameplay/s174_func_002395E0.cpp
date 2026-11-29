#include "common.h"
struct LN { LN* prev; LN* next; char val[4]; };
struct It {
    LN* p;
    It(LN* q) : p(q) {}
    bool operator==(It o) const { return p == o.p; }
    bool operator!=(It o) const { return p != o.p; }
    void* operator*() const { return p->val; }
    It& operator++() { p = p->next; return *this; }
};
struct S {
    int f0;
    char pad[8];
    LN hdr;
    It begin() { return It(hdr.next); }
    It end() { return It(&hdr); }
};
extern "C" void func_00239F00(void* v);
extern "C" void func_002395E0(S* s) {
    s->f0 = 0;
    It i = s->begin();
    It e = s->end();
    for (; i != e; ++i) func_00239F00(*i);
}
