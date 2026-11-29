#include "common.h"
struct N { N* a; N* b; };
struct L { int cnt; N first; };
extern "C" void func_002A3440(int* total, N** pos, L* l) {
    if (l->cnt) {
        N* last = *(N* volatile*)&l->first.b;
        N* first = *(N* volatile*)&l->first.a;
        N* p = *(N* volatile*)pos;
        l->first.b = &l->first;
        l->first.a = &l->first;
        p->a->b = last;
        last->a = p->a;
        p->a = first;
        first->b = p;
        *total = *total + l->cnt;
        l->cnt = 0;
    }
}
