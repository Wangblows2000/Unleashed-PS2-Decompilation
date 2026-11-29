#include "common.h"
struct N1 { N1* prev; N1* next; void* val; };
struct N2 { N2* prev; N2* next; char pad[8]; void* val; };
template <class N> struct H { N* prev; N* next; };
template <class N> struct It {
    N* p;
    It(N* q) : p(q) {}
};
struct O {
    char pad0[4];
    H<N1> h1;
    char padC[4];
    H<N2> h2;
    char pad18[0x24 - 0x18];
    void* p24;
};
extern "C" void func_002152F0(void* v, void* a);
extern "C" void func_002010A0(void* v, void* a);
extern "C" void func_00225D00(O* o, void* a) {
    {
        N1* e = (N1*)&o->h1;
        for (It<N1> i(o->h1.next); i.p != e; i.p = i.p->next) func_002152F0(i.p->val, a);
    }
    {
        N2* e = (N2*)&o->h2;
        for (It<N2> i(o->h2.next); i.p != e; i.p = i.p->next) func_002152F0(i.p->val, a);
    }
    if (o->p24) func_002010A0(o->p24, a);
}
