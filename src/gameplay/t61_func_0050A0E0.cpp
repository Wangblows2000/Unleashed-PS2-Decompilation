#include "common.h"
extern "C" void func_000D6BF0(void* p);
class UnkVirt_0050A0E0 { public: virtual ~UnkVirt_0050A0E0(); };
struct Node { Node* prev; Node* next; UnkVirt_0050A0E0 val; };
struct It { Node* p; It(const It& o) : p(o.p) {} };
extern "C" It func_0050A0E0(s32* size, It it) {
    Node* n = it.p;
    it.p = n->next;
    n->prev->next = n->next;
    n->next->prev = n->prev;
    UnkVirt_0050A0E0* v = &n->val;
    v->~UnkVirt_0050A0E0();
    func_000D6BF0(n);
    --*size;
    return it;
}
