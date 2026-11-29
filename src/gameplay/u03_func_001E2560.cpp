#include "common.h"
struct N { s32 pad; N* next; s32 val; };
struct It {
    N* p;
    It(N* q) : p(q) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return p != o.p; }
    It& operator++() { p = p->next; return *this; }
    N* operator->() const { return p; }
};
struct L { s32 n; N head; It begin() { return It(head.next); } It end() { return It(&head); } };
struct S { char pad[0x1000]; L l; };
extern "C" s32 func_001E2560(S* self, s32 v) {
    if (self->l.n == 0) return 0;
    It it = self->l.begin();
    It e = self->l.end();
    for (; it != e; ++it) {
        if (it->val == v) return 1;
    }
    return 0;
}
