#include "common.h"
extern "C" void func_000D6BF0(void*);
struct N { N* prev; N* next; };
struct It { N* p; It(const It& o) : p(o.p) {} };
struct L { int cnt; };
extern "C" It func_004FE180(L* l, It it) {
    N* n = it.p;
    N* nx = n->next;
    it.p = nx;
    n->prev->next = nx;
    n->next->prev = n->prev;
    func_000D6BF0(n);
    l->cnt--;
    return it;
}
