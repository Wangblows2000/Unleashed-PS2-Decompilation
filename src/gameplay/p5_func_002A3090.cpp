#include "common.h"
extern "C" void func_000D6BF0(void* p);
struct Str {
    u32 flags;
    u32 len;
    void* buf;
    ~Str() { if (flags & 1) func_000D6BF0(buf); }
};
struct Node {
    Node* prev;
    Node* next;
    Str val;
};
inline void destroy(Str* p) { if (p) p->~Str(); }
struct It {
    Node* p;
    It(const It& o) : p(o.p) {}
};
extern "C" It func_002A3090(u32* count, It pos) {
    Node* n = pos.p;
    Node* nx = n->next;
    Node* pv = n->prev;
    pos.p = nx;
    pv->next = nx;
    n->next->prev = n->prev;
    destroy(&n->val);
    func_000D6BF0(n);
    --*count;
    return pos;
}
