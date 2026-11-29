#include "common.h"
struct N363950 { N363950* prev; N363950* next; s32 x8; s32 val; };
struct It {
    N363950* p;
    It(N363950* q) : p(q) {}
    It(const It& o) : p(o.p) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return p != o.p; }
};
struct L363950 { s32 x0; N363950 head; };
struct S363950 { char pad[8]; L363950 list; };
extern "C" It func_003640A0(L363950* l, It it);
extern "C" void func_00363950(S363950* s, s32 key) {
    It it(s->list.head.next);
    It e(&s->list.head);
    while (it != e) {
        if (it.p->val == key) {
            it = func_003640A0(&s->list, it);
        } else {
            it.p = it.p->next;
        }
    }
}
