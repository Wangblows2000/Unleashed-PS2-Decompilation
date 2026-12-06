#include "common.h"
extern "C" void func_000D6BF0(void*);

struct Str {
    u32 flags;
    u32 len;
    char* ptr;
};

struct Node {
    Node* prev;
    Node* next;
    Str val;
};

struct It {
    Node* p;
    It(const It& o) : p(o.p) {}
};

static inline void strDtor(Str* s) {
    if (s) {
        if (s->flags & 1) func_000D6BF0(s->ptr);
    }
}

static inline void destroy(Str* s) {
    if (s) strDtor(s);
}

extern "C" It func_004D69F0(s32* size, It pos) {
    Node* n = pos.p;
    Node* nx = n->next;
    Node* pv = n->prev;
    pos.p = nx;
    pv->next = nx;
    n->next->prev = n->prev;
    destroy(&n->val);
    func_000D6BF0(n);
    (*size)--;
    return pos;
}
