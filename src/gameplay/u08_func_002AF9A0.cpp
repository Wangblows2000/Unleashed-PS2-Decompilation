#include "common.h"
struct Node { char pad[0x14]; void* v; };
extern "C" void func_002B08A0(void*);
extern "C" void func_000D6700(void*);
extern "C" void func_002B00D0(void*);
struct It;
extern "C" void func_000FEA60(It*);
struct It {
    Node* p;
    It(Node* n) : p(n) {}
    bool operator!=(It o) const { return p != o.p; }
    void operator++() { func_000FEA60(this); }
};
static inline void del(void* p) { if (p) func_000D6700(p); }
struct L {
    char pad0[4]; char sent[8]; Node* first; s32 n;
    It begin() { return It(first); }
    It end() { return It((Node*)sent); }
};
extern "C" void func_002AF9A0(L* s) {
    It it = s->begin();
    It e = s->end();
    for (; it != e; ++it) {
        func_002B08A0(it.p->v);
        if (it.p->v) { func_000D6700(it.p->v); it.p->v = 0; }
    }
    func_002B00D0(s);
    s->n = 0;
}
